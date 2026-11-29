/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* fm-desktop-icon-view.c - implementation of icon view for managing the desktop.

   Copyright (C) 2000, 2001 Eazel, Inc.mou

   The Gnome Library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public License as
   published by the Free Software Foundation; either version 2 of the
   License, or (at your option) any later version.

   The Gnome Library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with the Gnome Library; see the file COPYING.LIB.  If not,
   write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
   Boston, MA 02110-1335, USA.

   Authors: Mike Engber <engber@eazel.com>
   	    Gene Z. Ragan <gzr@eazel.com>
	    Miguel de Icaza <miguel@ximian.com>
*/

#include <config.h>

#include "super-files-desktop-icon-view.h"

#include "super-files-actions.h"
#include "super-files-application.h"
#include "super-files-desktop-manager.h"
#include "super-files-desktop-window.h"
#include "super-files-icon-view-container.h"
#include "super-files-view-factory.h"
#include "super-files-view.h"

#include <gtk/gtk.h>
#include <eel/eel-glib-extensions.h>
#include <eel/eel-gtk-extensions.h>
#include <eel/eel-vfs-extensions.h>
#include <fcntl.h>
#include <gdk/gdkx.h>
#include <glib/gi18n.h>
#include <libsuper-files-private/super-files-desktop-icon-file.h>
#include <libsuper-files-private/super-files-directory-notify.h>
#include <libsuper-files-private/super-files-file-changes-queue.h>
#include <libsuper-files-private/super-files-file-operations.h>
#include <libsuper-files-private/super-files-file-utilities.h>
#include <libsuper-files-private/super-files-ui-utilities.h>
#include <libsuper-files-private/super-files-global-preferences.h>
#include <libsuper-files-private/super-files-link.h>
#include <libsuper-files-private/super-files-metadata.h>
#include <libsuper-files-private/super-files-monitor.h>
#include <libsuper-files-private/super-files-program-choosing.h>
#include <libsuper-files-private/super-files-trash-monitor.h>
#include <libsuper-files-private/super-files-desktop-utils.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

/* Timeout to check the desktop directory for updates */
#define RESCAN_TIMEOUT 4

struct SuperFilesDesktopIconViewDetails
{
	GdkWindow *root_window;
	GtkActionGroup *desktop_action_group;
	guint desktop_merge_id;

	/* For the desktop rescanning
	 */
	gulong delayed_init_signal;
	guint reload_desktop_timeout;
	gboolean pending_rescan;
};

static void     default_zoom_level_changed                        (gpointer                user_data);
static void     real_merge_menus                                  (SuperFilesView        *view);
static void     real_update_menus                                 (SuperFilesView        *view);
static void     super_files_desktop_icon_view_update_icon_container_fonts  (SuperFilesDesktopIconView      *view);
static void     font_changed_callback                             (gpointer                callback_data);
static void     super_files_desktop_icon_view_constructed (GObject *object);

G_DEFINE_TYPE (SuperFilesDesktopIconView, super_files_desktop_icon_view, SUPER_FILES_TYPE_ICON_VIEW)

static char *desktop_directory;
static time_t desktop_dir_modify_time;

#define get_icon_container(w) super_files_icon_view_get_icon_container(SUPER_FILES_ICON_VIEW (w))

static void
desktop_directory_changed_callback (gpointer callback_data)
{
	g_free (desktop_directory);
	desktop_directory = super_files_get_desktop_directory ();
}

static void
update_margins (SuperFilesDesktopIconView *icon_view)
{
    SuperFilesIconContainer *icon_container;
    gint current_monitor;
    gint l, r, t, b;

    icon_container = get_icon_container (icon_view);

    g_object_get (SUPER_FILES_DESKTOP_WINDOW (gtk_widget_get_toplevel (GTK_WIDGET (icon_view))),
                  "monitor", &current_monitor,
                  NULL);

    super_files_desktop_manager_get_margins (super_files_desktop_manager_get (), current_monitor, &l, &r, &t, &b);

    super_files_icon_container_set_margins (icon_container, l, r, t, b);
}

static GdkFilterReturn
gdk_filter_func (GdkXEvent *gdk_xevent,
                 GdkEvent  *event,
                 gpointer   data)
{
    XEvent *xevent = gdk_xevent;
    SuperFilesDesktopIconView *icon_view;

    icon_view = SUPER_FILES_DESKTOP_ICON_VIEW (data);

    switch (xevent->type) {
        case PropertyNotify:
            if (xevent->xproperty.atom == gdk_x11_get_xatom_by_name ("_NET_WORKAREA")) {
                update_margins (icon_view);
            }
            break;
        default:
            break;
    }

    return GDK_FILTER_CONTINUE;
}

static const char *
real_get_id (SuperFilesView *view)
{
	return SUPER_FILES_DESKTOP_ICON_VIEW_ID;
}

static gboolean
should_show_file_on_current_monitor (SuperFilesView *view, SuperFilesFile *file)
{
    gint current_monitor = super_files_desktop_utils_get_monitor_for_widget (GTK_WIDGET (view));
    gint file_monitor = super_files_file_get_monitor_number (file);

    SuperFilesDesktopManager *dm = super_files_desktop_manager_get ();

    if (current_monitor == file_monitor) {
        return TRUE;
    }

    if (super_files_desktop_manager_get_primary_only (dm)) {
        return TRUE;
    }

    if (file_monitor > -1 &&
        !g_settings_get_boolean (super_files_desktop_preferences, SUPER_FILES_PREFERENCES_SHOW_ORPHANED_DESKTOP_ICONS)) {
        return FALSE;
    }

    if (file_monitor == -1) {
        /* New file, no previous metadata - this should go on the primary monitor */
        return super_files_desktop_manager_get_monitor_is_primary (dm, current_monitor);
    }

    if (!super_files_desktop_manager_get_monitor_is_active (dm, file_monitor)) {
        super_files_file_set_is_desktop_orphan (file, TRUE);
        if (super_files_desktop_manager_get_monitor_is_primary (dm, current_monitor)) {
            return TRUE;
        }
    }

    return FALSE;
}

static void
real_add_file (SuperFilesView *view, SuperFilesFile *file, SuperFilesDirectory *directory)
{
    SuperFilesIconView *icon_view;
    SuperFilesIconContainer *icon_container;

    g_assert (directory == super_files_view_get_model (view));

    if (!should_show_file_on_current_monitor (view, file)) {
        return;
    }

    icon_view = SUPER_FILES_ICON_VIEW (view);
    icon_container = get_icon_container (icon_view);

    if (super_files_icon_container_add (icon_container, SUPER_FILES_ICON_CONTAINER_ICON_DATA (file))) {
        super_files_file_ref (file);
    }
}

static void
unrealized_callback (GtkWidget *widget, SuperFilesDesktopIconView *desktop_icon_view)
{
  g_return_if_fail (desktop_icon_view->details->root_window != NULL);

  gdk_window_remove_filter (desktop_icon_view->details->root_window,
                            gdk_filter_func,
                            desktop_icon_view);

  desktop_icon_view->details->root_window = NULL;
}

static void
realized_callback (GtkWidget *widget, SuperFilesDesktopIconView *desktop_icon_view)
{
  GdkWindow *root_window;
  GdkScreen *screen;

  g_return_if_fail (desktop_icon_view->details->root_window == NULL);

  screen = gtk_widget_get_screen (widget);

  root_window = gdk_screen_get_root_window (screen);

  desktop_icon_view->details->root_window = root_window;

  update_margins (desktop_icon_view);

  /* Setup the property filter */
  gdk_window_set_events (root_window, GDK_PROPERTY_CHANGE_MASK);
  gdk_window_add_filter (root_window,
                         gdk_filter_func,
                         desktop_icon_view);
}

static void
super_files_desktop_icon_view_dispose (GObject *object)
{
	SuperFilesDesktopIconView *icon_view;
	GtkUIManager *ui_manager;

	icon_view = SUPER_FILES_DESKTOP_ICON_VIEW (object);

	/* Remove desktop rescan timeout. */
	if (icon_view->details->reload_desktop_timeout != 0) {
		g_source_remove (icon_view->details->reload_desktop_timeout);
		icon_view->details->reload_desktop_timeout = 0;
	}

	ui_manager = super_files_view_get_ui_manager (SUPER_FILES_VIEW (icon_view));
	if (ui_manager != NULL) {
		super_files_ui_unmerge_ui (ui_manager,
					&icon_view->details->desktop_merge_id,
					&icon_view->details->desktop_action_group);
	}

	g_signal_handlers_disconnect_by_func (super_files_icon_view_preferences,
					      default_zoom_level_changed,
					      icon_view);
	g_signal_handlers_disconnect_by_func (super_files_desktop_preferences,
					      font_changed_callback,
					      icon_view);

	g_signal_handlers_disconnect_by_func (super_files_preferences,
					      desktop_directory_changed_callback,
					      NULL);

	g_signal_handlers_disconnect_by_func (gnome_lockdown_preferences,
					      super_files_view_update_menus,
					      icon_view);

	G_OBJECT_CLASS (super_files_desktop_icon_view_parent_class)->dispose (object);
}

static void
super_files_desktop_icon_view_class_init (SuperFilesDesktopIconViewClass *class)
{
	SuperFilesViewClass *vclass;

	vclass = SUPER_FILES_VIEW_CLASS (class);

    G_OBJECT_CLASS (class)->dispose = super_files_desktop_icon_view_dispose;
	G_OBJECT_CLASS (class)->constructed = super_files_desktop_icon_view_constructed;

    SUPER_FILES_ICON_VIEW_CLASS (class)->use_grid_container = FALSE;

	vclass->merge_menus = real_merge_menus;
	vclass->update_menus = real_update_menus;
	vclass->get_view_id = real_get_id;
    vclass->add_file = real_add_file;

#if GTK_CHECK_VERSION(3, 21, 0)
	GtkWidgetClass *wclass = GTK_WIDGET_CLASS (class);
	gtk_widget_class_set_css_name (wclass, "super-files-desktop-icon-view");
#endif
	g_type_class_add_private (class, sizeof (SuperFilesDesktopIconViewDetails));
}

static void
desktop_icon_container_realize (GtkWidget *widget,
                                SuperFilesDesktopIconView *desktop_icon_view)
{
    GdkWindow *bin_window;
    GdkRGBA transparent = { 0, 0, 0, 0 };

    bin_window = gtk_layout_get_bin_window (GTK_LAYOUT (widget));
    gdk_window_set_background_rgba (bin_window, &transparent);
}

static SuperFilesZoomLevel
get_default_zoom_level (void)
{
	SuperFilesZoomLevel default_zoom_level;

	default_zoom_level = g_settings_get_enum (super_files_icon_view_preferences,
						  SUPER_FILES_PREFERENCES_ICON_VIEW_DEFAULT_ZOOM_LEVEL);

	return CLAMP (default_zoom_level, SUPER_FILES_ZOOM_LEVEL_SMALLEST, SUPER_FILES_ZOOM_LEVEL_LARGEST);
}

static void
default_zoom_level_changed (gpointer user_data)
{
	SuperFilesZoomLevel new_level;
	SuperFilesDesktopIconView *desktop_icon_view;

	desktop_icon_view = SUPER_FILES_DESKTOP_ICON_VIEW (user_data);
	new_level = get_default_zoom_level ();

	super_files_icon_container_set_zoom_level (get_icon_container (desktop_icon_view),
						new_level);
}

static gboolean
do_desktop_rescan (gpointer data)
{
	SuperFilesDesktopIconView *desktop_icon_view;
	struct stat buf;

	desktop_icon_view = SUPER_FILES_DESKTOP_ICON_VIEW (data);
	if (desktop_icon_view->details->pending_rescan) {
		return TRUE;
	}

	if (stat (desktop_directory, &buf) == -1) {
		return TRUE;
	}

	if (buf.st_ctime == desktop_dir_modify_time) {
		return TRUE;
	}

	desktop_icon_view->details->pending_rescan = TRUE;

	super_files_directory_force_reload
		(super_files_view_get_model (SUPER_FILES_VIEW (desktop_icon_view)));

	return TRUE;
}

static void
done_loading (SuperFilesDirectory *model,
	      SuperFilesDesktopIconView *desktop_icon_view)
{
	struct stat buf;

	desktop_icon_view->details->pending_rescan = FALSE;
	if (stat (desktop_directory, &buf) == -1) {
		return;
	}

	desktop_dir_modify_time = buf.st_ctime;
}

/* This function is used because the SuperFilesDirectory model does not
 * exist always in the desktop_icon_view, so we wait until it has been
 * instantiated.
 */
static void
delayed_init (SuperFilesDesktopIconView *desktop_icon_view)
{
	/* Keep track of the load time. */
	g_signal_connect_object (super_files_view_get_model (SUPER_FILES_VIEW (desktop_icon_view)),
				 "done_loading",
				 G_CALLBACK (done_loading), desktop_icon_view, 0);

	/* Monitor desktop directory. */
	desktop_icon_view->details->reload_desktop_timeout =
		g_timeout_add_seconds (RESCAN_TIMEOUT, do_desktop_rescan, desktop_icon_view);

	g_signal_handler_disconnect (desktop_icon_view,
				     desktop_icon_view->details->delayed_init_signal);

	desktop_icon_view->details->delayed_init_signal = 0;
}

static void
font_changed_callback (gpointer callback_data)
{
        g_return_if_fail (SUPER_FILES_IS_DESKTOP_ICON_VIEW (callback_data));

	super_files_desktop_icon_view_update_icon_container_fonts (SUPER_FILES_DESKTOP_ICON_VIEW (callback_data));
}

static void
super_files_desktop_icon_view_update_icon_container_fonts (SuperFilesDesktopIconView *icon_view)
{
	SuperFilesIconContainer *icon_container;
	char *font;

	icon_container = get_icon_container (icon_view);
	g_assert (icon_container != NULL);

	font = g_settings_get_string (super_files_desktop_preferences,
				      SUPER_FILES_PREFERENCES_DESKTOP_FONT);

	super_files_icon_container_set_font (icon_container, font);

	g_free (font);
}

static void
super_files_desktop_icon_view_init (SuperFilesDesktopIconView *desktop_icon_view)
{
    desktop_icon_view->details = G_TYPE_INSTANCE_GET_PRIVATE (desktop_icon_view,
                                                              SUPER_FILES_TYPE_DESKTOP_ICON_VIEW,
                                                              SuperFilesDesktopIconViewDetails);
}

static void
super_files_desktop_icon_view_constructed (GObject *object)
{
    SuperFilesDesktopIconView *desktop_icon_view;
    SuperFilesIconContainer *icon_container;
    GtkAllocation allocation;
    GtkAdjustment *hadj, *vadj;

    desktop_icon_view = SUPER_FILES_DESKTOP_ICON_VIEW (object);

    G_OBJECT_CLASS (super_files_desktop_icon_view_parent_class)->constructed (G_OBJECT (desktop_icon_view));

    if (desktop_directory == NULL) {
        g_signal_connect_swapped (super_files_preferences, "changed::" SUPER_FILES_PREFERENCES_DESKTOP_IS_HOME_DIR,
                      G_CALLBACK(desktop_directory_changed_callback),
                      NULL);
        desktop_directory_changed_callback (NULL);
    }

    icon_container = get_icon_container (desktop_icon_view);
    super_files_icon_container_set_use_drop_shadows (icon_container, TRUE);
    super_files_icon_view_container_set_sort_desktop (SUPER_FILES_ICON_VIEW_CONTAINER (icon_container), TRUE);

    /* Do a reload on the desktop if we don't have FAM, a smarter
     * way to keep track of the items on the desktop.
     */
    if (!super_files_monitor_active ()) {
        desktop_icon_view->details->delayed_init_signal = g_signal_connect_object
            (desktop_icon_view, "begin_loading",
             G_CALLBACK (delayed_init), desktop_icon_view, 0);
    }

    super_files_icon_container_set_is_fixed_size (icon_container, TRUE);
    super_files_icon_container_set_is_desktop (icon_container, TRUE);

    super_files_icon_container_set_store_layout_timestamps (icon_container, TRUE);

    /* Set allocation to be at 0, 0 */
    gtk_widget_get_allocation (GTK_WIDGET (icon_container), &allocation);
    allocation.x = 0;
    allocation.y = 0;
    gtk_widget_set_allocation (GTK_WIDGET (icon_container), &allocation);

    gtk_widget_queue_resize (GTK_WIDGET (icon_container));

    hadj = gtk_scrollable_get_hadjustment (GTK_SCROLLABLE (icon_container));
    vadj = gtk_scrollable_get_vadjustment (GTK_SCROLLABLE (icon_container));

    gtk_adjustment_set_value (hadj, 0);
    gtk_adjustment_set_value (vadj, 0);

    gtk_scrolled_window_set_shadow_type (GTK_SCROLLED_WINDOW (desktop_icon_view),
                         GTK_SHADOW_NONE);

    super_files_view_ignore_hidden_file_preferences
        (SUPER_FILES_VIEW (desktop_icon_view));

    super_files_view_set_show_foreign (SUPER_FILES_VIEW (desktop_icon_view),
                    FALSE);

    /* Set our default layout mode */
    super_files_icon_container_set_layout_mode (icon_container,
                         gtk_widget_get_direction (GTK_WIDGET(icon_container)) == GTK_TEXT_DIR_RTL ?
                         SUPER_FILES_ICON_LAYOUT_T_B_R_L :
                         SUPER_FILES_ICON_LAYOUT_T_B_L_R);

    g_signal_connect_object (icon_container, "realize",
                 G_CALLBACK (desktop_icon_container_realize), desktop_icon_view, 0);

    g_signal_connect_swapped (super_files_icon_view_preferences,
                  "changed::" SUPER_FILES_PREFERENCES_ICON_VIEW_DEFAULT_ZOOM_LEVEL,
                  G_CALLBACK (default_zoom_level_changed),
                  desktop_icon_view);

    g_signal_connect_object (desktop_icon_view, "realize",
                             G_CALLBACK (realized_callback), desktop_icon_view, 0);
    g_signal_connect_object (desktop_icon_view, "unrealize",
                             G_CALLBACK (unrealized_callback), desktop_icon_view, 0);

    g_signal_connect_swapped (super_files_desktop_preferences,
                  "changed::" SUPER_FILES_PREFERENCES_DESKTOP_FONT,
                  G_CALLBACK (font_changed_callback),
                  desktop_icon_view);

    default_zoom_level_changed (desktop_icon_view);
    super_files_desktop_icon_view_update_icon_container_fonts (desktop_icon_view);

    g_signal_connect_swapped (gnome_lockdown_preferences,
                  "changed::" SUPER_FILES_PREFERENCES_LOCKDOWN_COMMAND_LINE,
                  G_CALLBACK (super_files_view_update_menus),
                  desktop_icon_view);
}

static void
action_stretch_callback (GtkAction *action,
                         gpointer callback_data)
{
    g_assert (SUPER_FILES_IS_ICON_VIEW (callback_data));

    super_files_icon_container_show_stretch_handles (get_icon_container (callback_data));
}

static void
action_unstretch_callback (GtkAction *action,
                           gpointer callback_data)
{
    g_assert (SUPER_FILES_IS_ICON_VIEW (callback_data));

    super_files_icon_container_unstretch (get_icon_container (callback_data));
}

static void
action_empty_trash_conditional_callback (GtkAction *action,
					 gpointer data)
{
        g_assert (SUPER_FILES_IS_VIEW (data));

	super_files_file_operations_empty_trash (GTK_WIDGET (data));
}

static gboolean
trash_link_is_selection (SuperFilesView *view)
{
	GList *selection;
	SuperFilesDesktopLink *link;
	gboolean result;

	result = FALSE;

	selection = super_files_view_get_selection (view);

	if ((g_list_length (selection) == 1) &&
	    SUPER_FILES_IS_DESKTOP_ICON_FILE (selection->data)) {
		link = super_files_desktop_icon_file_get_link (SUPER_FILES_DESKTOP_ICON_FILE (selection->data));
		/* link may be NULL if the link was recently removed (unmounted) */
		if (link != NULL &&
		    super_files_desktop_link_get_link_type (link) == SUPER_FILES_DESKTOP_LINK_TRASH) {
			result = TRUE;
		}
		if (link) {
			g_object_unref (link);
		}
	}

	super_files_file_list_free (selection);

	return result;
}

static void
real_update_menus (SuperFilesView *view)
{
    SuperFilesDesktopIconView *desktop_view;
    SuperFilesIconContainer *icon_container;
    char *label;
    gint selection_count;

	gboolean include_empty_trash;
	GtkAction *action;

	g_assert (SUPER_FILES_IS_DESKTOP_ICON_VIEW (view));

	SUPER_FILES_VIEW_CLASS (super_files_desktop_icon_view_parent_class)->update_menus (view);

	desktop_view = SUPER_FILES_DESKTOP_ICON_VIEW (view);

	/* Empty Trash */
	include_empty_trash = trash_link_is_selection (view);
	action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
					      SUPER_FILES_ACTION_EMPTY_TRASH_CONDITIONAL);
	gtk_action_set_visible (action,
				include_empty_trash);
	if (include_empty_trash) {
		label = g_strdup (_("E_mpty Trash"));
		g_object_set (action , "label", label, NULL);
		gtk_action_set_sensitive (action,
					  !super_files_trash_monitor_is_empty ());
		g_free (label);
	}

    selection_count = super_files_view_get_selection_count (view);
    icon_container = get_icon_container (desktop_view);

    action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                          SUPER_FILES_ACTION_STRETCH);
    gtk_action_set_sensitive (action,
                              selection_count == 1 &&
                              icon_container != NULL &&
                              !super_files_icon_container_has_stretch_handles (icon_container));
    gtk_action_set_visible (action, TRUE);

    action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                          SUPER_FILES_ACTION_UNSTRETCH);
    g_object_set (action, "label",
                  (selection_count > 1) ?
                      _("Restore Icons' Original Si_zes")
                    : _("Restore Icon's Original Si_ze"),
                  NULL);
    gtk_action_set_sensitive (action,
                              icon_container != NULL &&
                              super_files_icon_container_is_stretched (icon_container));
    gtk_action_set_visible (action, TRUE);
}

static const GtkActionEntry desktop_view_entries[] = {
    /* name, stock id */         { "Stretch", NULL,
    /* label, accelerator */       N_("Resize Icon..."), NULL,
    /* tooltip */                  N_("Make the selected icon resizable"),
                                 G_CALLBACK (action_stretch_callback) },
    /* name, stock id */         { "Unstretch", NULL,
    /* label, accelerator */       N_("Restore Icons' Original Si_zes"), NULL,
    /* tooltip */                  N_("Restore each selected icon to its original size"),
                                 G_CALLBACK (action_unstretch_callback) },
    /* name, stock id */         { "Empty Trash Conditional", NULL,
    /* label, accelerator */       N_("Empty Trash"), NULL,
    /* tooltip */                  N_("Delete all items in the Trash"),
                                 G_CALLBACK (action_empty_trash_conditional_callback) }
};

static void
real_merge_menus (SuperFilesView *view)
{
	SuperFilesDesktopIconView *desktop_view;
	GtkUIManager *ui_manager;
	GtkActionGroup *action_group;

	SUPER_FILES_VIEW_CLASS (super_files_desktop_icon_view_parent_class)->merge_menus (view);

	desktop_view = SUPER_FILES_DESKTOP_ICON_VIEW (view);

	ui_manager = super_files_view_get_ui_manager (view);

	action_group = gtk_action_group_new ("DesktopViewActions");
	gtk_action_group_set_translation_domain (action_group, GETTEXT_PACKAGE);
	desktop_view->details->desktop_action_group = action_group;
	gtk_action_group_add_actions (action_group,
				      desktop_view_entries, G_N_ELEMENTS (desktop_view_entries),
				      view);

	gtk_ui_manager_insert_action_group (ui_manager, action_group, 0);
	g_object_unref (action_group); /* owned by ui manager */

	desktop_view->details->desktop_merge_id =
		gtk_ui_manager_add_ui_from_resource (ui_manager, "/org/superfiles/super-files-desktop-icon-view-ui.xml", NULL);
}

static SuperFilesView *
super_files_desktop_icon_view_create (SuperFilesWindowSlot *slot)
{
	SuperFilesIconView *view;

	view = g_object_new (SUPER_FILES_TYPE_DESKTOP_ICON_VIEW,
			     "window-slot", slot,
			     "supports-zooming", FALSE,
			     "supports-auto-layout", FALSE,
			     "is-desktop", TRUE,
			     "supports-keep-aligned", TRUE,
			     "supports-labels-beside-icons", FALSE,
			     NULL);
	return SUPER_FILES_VIEW (view);
}

static gboolean
super_files_desktop_icon_view_supports_uri (const char *uri,
				   GFileType file_type,
				   const char *mime_type)
{
	if (g_str_has_prefix (uri, EEL_DESKTOP_URI)) {
		return TRUE;
	}

	return FALSE;
}

static SuperFilesViewInfo super_files_desktop_icon_view = {
	(char *)SUPER_FILES_DESKTOP_ICON_VIEW_ID,
	(char *)"Desktop View",
	(char *)"_Desktop",
	(char *)N_("The desktop view encountered an error."),
	(char *)N_("The desktop view encountered an error while starting up."),
	(char *)"Display this location with the desktop view.",
	super_files_desktop_icon_view_create,
	super_files_desktop_icon_view_supports_uri
};

void
super_files_desktop_icon_view_register (void)
{
	super_files_desktop_icon_view.error_label = _(super_files_desktop_icon_view.error_label);
	super_files_desktop_icon_view.startup_error_label = _(super_files_desktop_icon_view.startup_error_label);

	super_files_view_factory_register (&super_files_desktop_icon_view);
}

