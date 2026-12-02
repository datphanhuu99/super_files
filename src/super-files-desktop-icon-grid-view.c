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

#include "super-files-desktop-icon-grid-view.h"

#include "super-files-actions.h"
#include "super-files-application.h"
#include "super-files-desktop-manager.h"
#include "super-files-desktop-window.h"
#include "super-files-desktop-overlay.h"
#include "super-files-icon-view-grid-container.h"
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

struct SuperFilesDesktopIconGridViewDetails
{
	GdkWindow *root_window;
	GtkActionGroup *desktop_action_group;
	guint desktop_merge_id;

	/* For the desktop rescanning
	 */
	gulong delayed_init_signal;
	guint reload_desktop_timeout;
	gboolean pending_rescan;
    gboolean updating_menus;
};

typedef struct {
    const char *action;
    const char *metadata_text;
    const SuperFilesFileSortType sort_type;
} DesktopSortCriterion;

static const DesktopSortCriterion sort_criteria[] = {
    {
        "Desktop Sort by Name",
        "name",
        SUPER_FILES_FILE_SORT_BY_DISPLAY_NAME
    },
    {
        "Desktop Sort by Size",
        "size",
        SUPER_FILES_FILE_SORT_BY_SIZE
    },
    {
        "Desktop Sort by Type",
        "detailed_type",
        SUPER_FILES_FILE_SORT_BY_DETAILED_TYPE
    },
    {
        "Desktop Sort by Date",
        "modification date",
        SUPER_FILES_FILE_SORT_BY_MTIME
    },
    {
        "Desktop Sort by Extension",
        "extension",
        SUPER_FILES_FILE_SORT_BY_EXTENSION
    }
};

static void     real_merge_menus                                  (SuperFilesView        *view);
static void     real_update_menus                                 (SuperFilesView        *view);
static void     super_files_desktop_icon_grid_view_update_icon_container_fonts  (SuperFilesDesktopIconGridView      *view);
static void     font_changed_callback                             (gpointer                callback_data);
static void     super_files_desktop_icon_grid_view_constructed (GObject *object);

G_DEFINE_TYPE (SuperFilesDesktopIconGridView, super_files_desktop_icon_grid_view, SUPER_FILES_TYPE_ICON_VIEW)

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
update_margins (SuperFilesDesktopIconGridView *icon_view)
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
    SuperFilesDesktopIconGridView *icon_view;

    icon_view = SUPER_FILES_DESKTOP_ICON_GRID_VIEW (data);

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
	return SUPER_FILES_DESKTOP_ICON_GRID_VIEW_IID;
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
super_files_desktop_icon_grid_view_remove_file (SuperFilesView *view, SuperFilesFile *file, SuperFilesDirectory *directory)
{
    /* This used to assert that 'directory == super_files_view_get_model (view)', but that
     * resulted in a lot of crash reports (bug #352592). I don't see how that trace happens.
     * It seems that somehow we get a files_changed event sent to the view from a directory
     * that isn't the model, but the code disables the monitor and signal callback handlers when
     * changing directories. Maybe we can get some more information when this happens.
     * Further discussion in bug #368178.
     */
    if (directory != super_files_view_get_model (view)) {
        char *file_uri, *dir_uri, *model_uri;
        file_uri = super_files_file_get_uri (file);
        dir_uri = super_files_directory_get_uri (directory);
        model_uri = super_files_directory_get_uri (super_files_view_get_model (view));
        g_warning ("super_files_icon_view_remove_file() - directory not icon view model, shouldn't happen.\n"
               "file: %p:%s, dir: %p:%s, model: %p:%s, view loading: %d\n"
               "If you see this, please add this info to http://bugzilla.gnome.org/show_bug.cgi?id=368178",
               file, file_uri, directory, dir_uri, super_files_view_get_model (view), model_uri, super_files_view_get_loading (view));
        g_free (file_uri);
        g_free (dir_uri);
        g_free (model_uri);
    }

    if (super_files_icon_container_remove (get_icon_container (view), SUPER_FILES_ICON_CONTAINER_ICON_DATA (file))) {
        super_files_file_unref (file);
    }
}

static void
super_files_desktop_icon_grid_view_add_file (SuperFilesView *view, SuperFilesFile *file, SuperFilesDirectory *directory)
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
super_files_desktop_icon_grid_view_file_changed (SuperFilesView *view, SuperFilesFile *file, SuperFilesDirectory *directory)
{
    SuperFilesIconView *icon_view;

    g_assert (directory == super_files_view_get_model (view));

    g_return_if_fail (view != NULL);
    icon_view = SUPER_FILES_ICON_VIEW (view);


    if (!should_show_file_on_current_monitor (view, file)) {
        super_files_desktop_icon_grid_view_remove_file (view, file, directory);
    } else {
        super_files_icon_container_request_update (get_icon_container (icon_view),
                                            SUPER_FILES_ICON_CONTAINER_ICON_DATA (file));
    }
}

static void
unrealized_callback (GtkWidget *widget, SuperFilesDesktopIconGridView *desktop_icon_grid_view)
{
  g_return_if_fail (desktop_icon_grid_view->details->root_window != NULL);

  gdk_window_remove_filter (desktop_icon_grid_view->details->root_window,
                            gdk_filter_func,
                            desktop_icon_grid_view);

  desktop_icon_grid_view->details->root_window = NULL;
}

static void
realized_callback (GtkWidget *widget, SuperFilesDesktopIconGridView *desktop_icon_grid_view)
{
  GdkWindow *root_window;
  GdkScreen *screen;

  g_return_if_fail (desktop_icon_grid_view->details->root_window == NULL);

  screen = gtk_widget_get_screen (widget);

  root_window = gdk_screen_get_root_window (screen);

  desktop_icon_grid_view->details->root_window = root_window;

  update_margins (desktop_icon_grid_view);

  /* Setup the property filter */
  gdk_window_set_events (root_window, GDK_PROPERTY_CHANGE_MASK);
  gdk_window_add_filter (root_window,
                         gdk_filter_func,
                         desktop_icon_grid_view);
}

static void
super_files_desktop_icon_grid_view_dispose (GObject *object)
{
	SuperFilesDesktopIconGridView *icon_view;
	GtkUIManager *ui_manager;

	icon_view = SUPER_FILES_DESKTOP_ICON_GRID_VIEW (object);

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

	g_signal_handlers_disconnect_by_func (super_files_desktop_preferences,
					      font_changed_callback,
					      icon_view);

	g_signal_handlers_disconnect_by_func (super_files_preferences,
					      desktop_directory_changed_callback,
					      NULL);

	g_signal_handlers_disconnect_by_func (gnome_lockdown_preferences,
					      super_files_view_update_menus,
					      icon_view);

	G_OBJECT_CLASS (super_files_desktop_icon_grid_view_parent_class)->dispose (object);
}

static void
super_files_desktop_icon_grid_view_class_init (SuperFilesDesktopIconGridViewClass *class)
{
	SuperFilesViewClass *vclass;

	vclass = SUPER_FILES_VIEW_CLASS (class);

    G_OBJECT_CLASS (class)->dispose = super_files_desktop_icon_grid_view_dispose;
	G_OBJECT_CLASS (class)->constructed = super_files_desktop_icon_grid_view_constructed;

    SUPER_FILES_ICON_VIEW_CLASS (class)->use_grid_container = TRUE;

	vclass->merge_menus = real_merge_menus;
	vclass->update_menus = real_update_menus;
	vclass->get_view_id = real_get_id;
    vclass->add_file = super_files_desktop_icon_grid_view_add_file;
    vclass->file_changed = super_files_desktop_icon_grid_view_file_changed;
    vclass->remove_file = super_files_desktop_icon_grid_view_remove_file;

#if GTK_CHECK_VERSION(3, 21, 0)
	GtkWidgetClass *wclass = GTK_WIDGET_CLASS (class);
	gtk_widget_class_set_css_name (wclass, "super-files-desktop-icon-view");
#endif
	g_type_class_add_private (class, sizeof (SuperFilesDesktopIconGridViewDetails));
}

static void
desktop_icon_container_realize (GtkWidget *widget,
                                SuperFilesDesktopIconGridView *desktop_icon_grid_view)
{
    GdkWindow *bin_window;
    GdkRGBA transparent = { 0, 0, 0, 0 };

    bin_window = gtk_layout_get_bin_window (GTK_LAYOUT (widget));
    gdk_window_set_background_rgba (bin_window, &transparent);
}

static gboolean
do_desktop_rescan (gpointer data)
{
	SuperFilesDesktopIconGridView *desktop_icon_grid_view;
	struct stat buf;

	desktop_icon_grid_view = SUPER_FILES_DESKTOP_ICON_GRID_VIEW (data);
	if (desktop_icon_grid_view->details->pending_rescan) {
		return TRUE;
	}

	if (stat (desktop_directory, &buf) == -1) {
		return TRUE;
	}

	if (buf.st_ctime == desktop_dir_modify_time) {
		return TRUE;
	}

	desktop_icon_grid_view->details->pending_rescan = TRUE;

	super_files_directory_force_reload
		(super_files_view_get_model (SUPER_FILES_VIEW (desktop_icon_grid_view)));

	return TRUE;
}

static void
done_loading (SuperFilesDirectory *model,
	      SuperFilesDesktopIconGridView *desktop_icon_grid_view)
{
	struct stat buf;

	desktop_icon_grid_view->details->pending_rescan = FALSE;
	if (stat (desktop_directory, &buf) == -1) {
		return;
	}

	desktop_dir_modify_time = buf.st_ctime;
}

/* This function is used because the SuperFilesDirectory model does not
 * exist always in the desktop_icon_grid_view, so we wait until it has been
 * instantiated.
 */
static void
delayed_init (SuperFilesDesktopIconGridView *desktop_icon_grid_view)
{
	/* Keep track of the load time. */
	g_signal_connect_object (super_files_view_get_model (SUPER_FILES_VIEW (desktop_icon_grid_view)),
				 "done_loading",
				 G_CALLBACK (done_loading), desktop_icon_grid_view, 0);

	/* Monitor desktop directory. */
	desktop_icon_grid_view->details->reload_desktop_timeout =
		g_timeout_add_seconds (RESCAN_TIMEOUT, do_desktop_rescan, desktop_icon_grid_view);

	g_signal_handler_disconnect (desktop_icon_grid_view,
				     desktop_icon_grid_view->details->delayed_init_signal);

	desktop_icon_grid_view->details->delayed_init_signal = 0;
    desktop_icon_grid_view->details->updating_menus = FALSE;
}

static void
font_changed_callback (gpointer callback_data)
{
        g_return_if_fail (SUPER_FILES_IS_DESKTOP_ICON_GRID_VIEW (callback_data));

	super_files_desktop_icon_grid_view_update_icon_container_fonts (SUPER_FILES_DESKTOP_ICON_GRID_VIEW (callback_data));
}

static void
super_files_desktop_icon_grid_view_update_icon_container_fonts (SuperFilesDesktopIconGridView *icon_view)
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
super_files_desktop_icon_grid_view_init (SuperFilesDesktopIconGridView *desktop_icon_grid_view)
{
    desktop_icon_grid_view->details = G_TYPE_INSTANCE_GET_PRIVATE (desktop_icon_grid_view,
                                                                   SUPER_FILES_TYPE_DESKTOP_ICON_GRID_VIEW,
                                                                   SuperFilesDesktopIconGridViewDetails);
}

static void
super_files_desktop_icon_grid_view_constructed (GObject *object)
{
    SuperFilesDesktopIconGridView *desktop_icon_grid_view;
    SuperFilesIconContainer *icon_container;
    GtkAllocation allocation;
    GtkAdjustment *hadj, *vadj;

    desktop_icon_grid_view = SUPER_FILES_DESKTOP_ICON_GRID_VIEW (object);

    G_OBJECT_CLASS (super_files_desktop_icon_grid_view_parent_class)->constructed (G_OBJECT (desktop_icon_grid_view));

    if (desktop_directory == NULL) {
        g_signal_connect_swapped (super_files_preferences, "changed::" SUPER_FILES_PREFERENCES_DESKTOP_IS_HOME_DIR,
                      G_CALLBACK(desktop_directory_changed_callback),
                      NULL);
        desktop_directory_changed_callback (NULL);
    }

    icon_container = get_icon_container (desktop_icon_grid_view);
    super_files_icon_container_set_use_drop_shadows (icon_container, TRUE);
    super_files_icon_view_grid_container_set_sort_desktop (SUPER_FILES_ICON_VIEW_GRID_CONTAINER (icon_container), TRUE);

    /* Do a reload on the desktop if we don't have FAM, a smarter
     * way to keep track of the items on the desktop.
     */
    if (!super_files_monitor_active ()) {
        desktop_icon_grid_view->details->delayed_init_signal = g_signal_connect_object
            (desktop_icon_grid_view, "begin_loading",
             G_CALLBACK (delayed_init), desktop_icon_grid_view, 0);
    }

    super_files_icon_container_set_is_fixed_size (icon_container, TRUE);
    super_files_icon_container_set_is_desktop (icon_container, TRUE);
    super_files_icon_container_set_keep_aligned (icon_container, TRUE);

    SUPER_FILES_ICON_VIEW_GRID_CONTAINER (icon_container)->horizontal = FALSE;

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

    gtk_scrolled_window_set_shadow_type (GTK_SCROLLED_WINDOW (desktop_icon_grid_view),
                         GTK_SHADOW_NONE);

    super_files_view_ignore_hidden_file_preferences
        (SUPER_FILES_VIEW (desktop_icon_grid_view));

    super_files_view_set_show_foreign (SUPER_FILES_VIEW (desktop_icon_grid_view),
                    FALSE);

    g_signal_connect_object (icon_container, "realize",
                 G_CALLBACK (desktop_icon_container_realize), desktop_icon_grid_view, 0);

    g_signal_connect_object (desktop_icon_grid_view, "realize",
                             G_CALLBACK (realized_callback), desktop_icon_grid_view, 0);
    g_signal_connect_object (desktop_icon_grid_view, "unrealize",
                             G_CALLBACK (unrealized_callback), desktop_icon_grid_view, 0);

    g_signal_connect_swapped (super_files_desktop_preferences,
                  "changed::" SUPER_FILES_PREFERENCES_DESKTOP_FONT,
                  G_CALLBACK (font_changed_callback),
                  desktop_icon_grid_view);

    super_files_desktop_icon_grid_view_update_icon_container_fonts (desktop_icon_grid_view);

    g_signal_connect_swapped (gnome_lockdown_preferences,
                  "changed::" SUPER_FILES_PREFERENCES_LOCKDOWN_COMMAND_LINE,
                  G_CALLBACK (super_files_view_update_menus),
                  desktop_icon_grid_view);
}

static void
action_empty_trash_conditional_callback (GtkAction *action,
                                         gpointer   data)
{
    g_assert (SUPER_FILES_IS_VIEW (data));

    super_files_file_operations_empty_trash (GTK_WIDGET (data));
}

static void
clear_orphan_states (SuperFilesDesktopIconGridView *view)
{
    GList *icons;

    for (icons = get_icon_container (view)->details->icons; icons != NULL; icons = icons->next) {
        SuperFilesFile *file;
        SuperFilesIcon *icon;

        icon = icons->data;

        file = SUPER_FILES_FILE (icon->data);
        super_files_file_set_is_desktop_orphan (file, FALSE);
    }
}

static void
action_auto_arrange_callback (GtkAction *action,
                              SuperFilesDesktopIconGridView *view)
{
    gboolean new;

    g_assert (SUPER_FILES_IS_VIEW (view));

    if (view->details->updating_menus) {
        return;
    }

    new = gtk_toggle_action_get_active (GTK_TOGGLE_ACTION (action));

    clear_orphan_states (view);
    super_files_icon_view_set_sort_reversed (SUPER_FILES_ICON_VIEW (view), FALSE, TRUE);

    super_files_icon_container_set_auto_layout (get_icon_container (view), new);

    super_files_icon_container_store_layout_timestamps_now (get_icon_container (view));
}

static void
action_reverse_sort_callback (GtkAction               *action,
                              SuperFilesDesktopIconGridView *view)
{
    SuperFilesIconContainer *container;
    gboolean new;

    g_assert (SUPER_FILES_IS_VIEW (view));

    if (view->details->updating_menus) {
        return;
    }

    container = get_icon_container (view);
    new = gtk_toggle_action_get_active (GTK_TOGGLE_ACTION (action));

    clear_orphan_states (view);

    container->details->needs_resort = TRUE;

    super_files_icon_view_set_sort_reversed (SUPER_FILES_ICON_VIEW (view), new, TRUE);
    super_files_icon_container_sort (get_icon_container (view));
    super_files_icon_container_redo_layout (container);

    super_files_view_update_menus (SUPER_FILES_VIEW (view));

    super_files_icon_container_store_layout_timestamps_now (get_icon_container (view));
}

static void
set_sort_type (SuperFilesDesktopIconGridView *view,
               GtkAction               *action,
               SuperFilesFileSortType         type)
{
    if (view->details->updating_menus) {
        return;
    }

    clear_orphan_states (view);

    super_files_icon_view_set_sort_reversed (SUPER_FILES_ICON_VIEW (view), FALSE, TRUE);
    super_files_icon_view_set_sort_criterion_by_sort_type (SUPER_FILES_ICON_VIEW (view), type);

    super_files_icon_container_redo_layout (get_icon_container (view));

    super_files_view_update_menus (SUPER_FILES_VIEW (view));

    super_files_icon_container_store_layout_timestamps_now (get_icon_container (view));
}

static void
action_show_overlay (GtkAction               *action,
                     SuperFilesDesktopIconGridView *view)
{
    super_files_desktop_manager_show_desktop_overlay (super_files_desktop_manager_get (),
                                               super_files_desktop_utils_get_monitor_for_widget (GTK_WIDGET (view)));
}

static void
set_direction (SuperFilesDesktopIconGridView *view,
               gboolean                 horizontal)
{
    SuperFilesFile *file;
    SuperFilesIconContainer *container;

    if (view->details->updating_menus) {
        return;
    }

    clear_orphan_states (view);

    container = get_icon_container (view);
    file = super_files_view_get_directory_as_file (SUPER_FILES_VIEW (view));

    super_files_icon_container_set_horizontal_layout (container, horizontal);
    container->details->needs_resort = TRUE;

    super_files_icon_view_set_sort_reversed (SUPER_FILES_ICON_VIEW (view), FALSE, TRUE);
    super_files_icon_container_sort (get_icon_container (view));
    super_files_icon_container_redo_layout (get_icon_container (view));

    super_files_icon_view_set_directory_horizontal_layout (SUPER_FILES_ICON_VIEW (view), file, horizontal);

    super_files_view_update_menus (SUPER_FILES_VIEW (view));

    super_files_icon_container_store_layout_timestamps_now (get_icon_container (view));
}

static void
action_layout_direction_callback (GtkAction               *action,
                                  GtkRadioAction          *current,
                                  SuperFilesDesktopIconGridView *view)
{
    SuperFilesDesktopLayoutDirection direction;

    direction = gtk_radio_action_get_current_value (current);

    switch (direction) {
        case DESKTOP_ARRANGE_HORIZONTAL:
            set_direction (view, TRUE);
            break;
        case DESKTOP_ARRANGE_VERTICAL:
            set_direction (view, FALSE);
            break;
        default:
            break;
    }
}

static void
action_desktop_size_callback (GtkAction               *action,
                              GtkRadioAction          *current,
                              SuperFilesDesktopIconGridView *view)
{
    SuperFilesZoomLevel level;
    SuperFilesIconContainer *container;

    if (view->details->updating_menus) {
        return;
    }

    container = get_icon_container (view);

    level = gtk_radio_action_get_current_value (current);

    super_files_view_zoom_to_level (SUPER_FILES_VIEW (view), level);

    clear_orphan_states (view);

    /* TODO: Instead of switching back to defaults, re-align the existing icons
     * into the new slots.  This is complicated, due to how the redo_layout_internal
     * function works. */

    container->details->needs_resort = TRUE;
    container->details->auto_layout = TRUE;

    super_files_icon_container_redo_layout (container);

    super_files_view_update_menus (SUPER_FILES_VIEW (view));

    super_files_icon_container_store_layout_timestamps_now (get_icon_container (view));
}

static void
action_sort_order_callback (GtkAction               *action,
                            GtkRadioAction          *current,
                            SuperFilesDesktopIconGridView *view)
{
    SuperFilesFileSortType type;

    g_assert (SUPER_FILES_IS_VIEW (view));

    if (view->details->updating_menus) {
        return;
    }

    type = gtk_radio_action_get_current_value (current);

    set_sort_type (view, action, type);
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
	SuperFilesDesktopIconGridView *desktop_view;
    SuperFilesIconContainer *container;
    SuperFilesFile *file;
	char *label;
	gboolean include_empty_trash;
    gboolean horizontal_layout;
    gboolean auto_arrange, reversed;
    gint i;

    GtkUIManager *ui_manager;
	GtkAction *action;
    GList *groups, *l;

	g_assert (SUPER_FILES_IS_DESKTOP_ICON_GRID_VIEW (view));

    container = get_icon_container (view);

    desktop_view = SUPER_FILES_DESKTOP_ICON_GRID_VIEW (view);
    desktop_view->details->updating_menus = TRUE;

	SUPER_FILES_VIEW_CLASS (super_files_desktop_icon_grid_view_parent_class)->update_menus (view);

    /* Empty Trash */
    include_empty_trash = trash_link_is_selection (view);
    action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                          SUPER_FILES_ACTION_EMPTY_TRASH_CONDITIONAL);
    gtk_action_set_visible (action, include_empty_trash);

    if (include_empty_trash) {
        label = g_strdup (_("E_mpty Trash"));
        g_object_set (action , "label", label, NULL);
        gtk_action_set_sensitive (action, !super_files_trash_monitor_is_empty ());
        g_free (label);
    }

    file = super_files_view_get_directory_as_file (SUPER_FILES_VIEW (desktop_view));

    horizontal_layout = super_files_icon_view_get_directory_horizontal_layout (SUPER_FILES_ICON_VIEW (desktop_view), file);

    action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                          "Horizontal Layout");
    gtk_toggle_action_set_active (GTK_TOGGLE_ACTION (action), horizontal_layout);

    action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                          "Vertical Layout");
    gtk_toggle_action_set_active (GTK_TOGGLE_ACTION (action), !horizontal_layout);

    auto_arrange = super_files_icon_container_is_auto_layout (container);

    action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                          "Desktop Autoarrange");
    gtk_toggle_action_set_active (GTK_TOGGLE_ACTION (action), auto_arrange);

    reversed = super_files_icon_view_get_directory_sort_reversed (SUPER_FILES_ICON_VIEW (desktop_view), file);

    action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                          "Desktop Reverse Sort");

    gtk_toggle_action_set_active (GTK_TOGGLE_ACTION (action), reversed);

    gchar *order;

    order = super_files_icon_view_get_directory_sort_by (SUPER_FILES_ICON_VIEW (desktop_view), file);

    for (i = 0; i < G_N_ELEMENTS (sort_criteria); i++) {
        action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                              sort_criteria[i].action);

        if (g_strcmp0 (order, sort_criteria[i].metadata_text) == 0) {
            gtk_radio_action_set_current_value (GTK_RADIO_ACTION (action),
                                                sort_criteria[i].sort_type);
            break;
        }
    }

    g_free (order);

    /* Update zoom radio */

    switch (super_files_view_get_zoom_level (SUPER_FILES_VIEW (desktop_view))) {
        case SUPER_FILES_ZOOM_LEVEL_SMALLER:
            action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                                  "Desktop Smaller");
            break;
        case SUPER_FILES_ZOOM_LEVEL_SMALL:
            action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                                  "Desktop Small");
            break;
        case SUPER_FILES_ZOOM_LEVEL_LARGE:
            action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                                  "Desktop Large");
            break;
        case SUPER_FILES_ZOOM_LEVEL_LARGER:
            action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                                  "Desktop Larger");
            break;
        case SUPER_FILES_ZOOM_LEVEL_STANDARD:
        case SUPER_FILES_ZOOM_LEVEL_NULL:
        case SUPER_FILES_ZOOM_LEVEL_SMALLEST:
        case SUPER_FILES_ZOOM_LEVEL_LARGEST:
        default:
            action = gtk_action_group_get_action (desktop_view->details->desktop_action_group,
                                                  "Desktop Normal");
            break;
    }

    gtk_toggle_action_set_active (GTK_TOGGLE_ACTION (action), TRUE);

    desktop_view->details->updating_menus = FALSE;

    ui_manager = super_files_view_get_ui_manager (view);
    groups = gtk_ui_manager_get_action_groups (ui_manager);

    /* These actions are set up in SuperFilesIconView, but we want to replace it all with the
     * desktop submenu.  This could be avoided by creating an additional subclass of SuperFilesIconView
     * to implement these things, but this is simpler for now.
     */
    for (l = groups; l != NULL; l = l->next) {
        GtkActionGroup *group;

        group = GTK_ACTION_GROUP (l->data);

        action = gtk_action_group_get_action (group, SUPER_FILES_ACTION_CLEAN_UP);
        if (action != NULL) {
            gtk_action_set_visible (action, FALSE);
        }
        action = gtk_action_group_get_action (group, SUPER_FILES_ACTION_KEEP_ALIGNED);
        if (action != NULL) {
            gtk_action_set_visible (action, FALSE);
        }
        action = gtk_action_group_get_action (group, SUPER_FILES_ACTION_ARRANGE_ITEMS);
        if (action != NULL) {
            gtk_action_set_visible (action, FALSE);
        }
    }
}

static const GtkToggleActionEntry desktop_grid_toggle_entries[] = {
  /* name, stock id */      { "Desktop Autoarrange", NULL,
  /* label, accelerator */    N_("Auto-arrange"), NULL,
  /* tooltip */               NULL,
                              G_CALLBACK (action_auto_arrange_callback),
                              0 },
  /* name, stock id */      { "Desktop Reverse Sort", NULL,
  /* label, accelerator */    N_("Reverse sort"), NULL,
  /* tooltip */               NULL,
                              G_CALLBACK (action_reverse_sort_callback),
                              0 }
};

static const GtkRadioActionEntry desktop_size_radio_entries[] = {
  { "Desktop Smaller", NULL,
    N_("Smaller"), NULL,
    NULL,
    SUPER_FILES_ZOOM_LEVEL_SMALLER },
  { "Desktop Small", NULL,
    N_("Small"), NULL,
    NULL,
    SUPER_FILES_ZOOM_LEVEL_SMALL },
  { "Desktop Normal", NULL,
    N_("Normal"), NULL,
    NULL,
    SUPER_FILES_ZOOM_LEVEL_STANDARD },
  { "Desktop Large", NULL,
    N_("Large"), NULL,
    NULL,
    SUPER_FILES_ZOOM_LEVEL_LARGE },
  { "Desktop Larger", NULL,
    N_("Larger"), NULL,
    NULL,
    SUPER_FILES_ZOOM_LEVEL_LARGER },
};

static const GtkRadioActionEntry desktop_direction_radio_entries[] = {
    { "Vertical Layout", NULL,
      N_("_Vertical"), NULL,
      NULL,
      DESKTOP_ARRANGE_VERTICAL },
    { "Horizontal Layout", NULL,
      N_("_Horizontal"), NULL,
      NULL,
      DESKTOP_ARRANGE_HORIZONTAL }
};

static const GtkRadioActionEntry desktop_sort_radio_entries[] = {
    { "Desktop Sort by Name", NULL,
      N_("Name"), NULL,
      NULL,
      SUPER_FILES_FILE_SORT_BY_DISPLAY_NAME },
    { "Desktop Sort by Size", NULL,
      N_("Size"), NULL,
      NULL,
      SUPER_FILES_FILE_SORT_BY_SIZE },
    { "Desktop Sort by Type", NULL,
      N_("Type"), NULL,
      NULL,
      SUPER_FILES_FILE_SORT_BY_DETAILED_TYPE },
    { "Desktop Sort by Date", NULL,
      N_("Date"), NULL,
      NULL,
      SUPER_FILES_FILE_SORT_BY_MTIME },
    { "Desktop Sort by Extension", NULL,
      N_("Extension"), NULL,
      NULL,
      SUPER_FILES_FILE_SORT_BY_EXTENSION }
};

static const GtkActionEntry desktop_grid_entries[] = {
    /* name, stock id, label */  { "Desktop Submenu", NULL, N_("_Sort") },
    /* name, stock id, label */  { "Desktop Zoom", NULL, N_("_Icon Size") },
    /* name, stock id */
    { "Empty Trash Conditional", NULL,
      /* label, accelerator */
      N_("Empty Trash"), NULL,
      /* tooltip */
      N_("Delete all items in the Trash"),
      G_CALLBACK (action_empty_trash_conditional_callback) },

    { "Show Desktop Overlay", NULL,
      N_("_Customize"), NULL,
      N_("Adjust the desktop layout for this monitor"),
      G_CALLBACK (action_show_overlay) },
};

static void
real_merge_menus (SuperFilesView *view)
{
	SuperFilesDesktopIconGridView *desktop_view;
    GtkUIManager *ui_manager;
	GtkActionGroup *action_group;

	SUPER_FILES_VIEW_CLASS (super_files_desktop_icon_grid_view_parent_class)->merge_menus (view);

	desktop_view = SUPER_FILES_DESKTOP_ICON_GRID_VIEW (view);

	ui_manager = super_files_view_get_ui_manager (view);

	action_group = gtk_action_group_new ("DesktopViewActions");
	gtk_action_group_set_translation_domain (action_group, GETTEXT_PACKAGE);
	desktop_view->details->desktop_action_group = action_group;

    gtk_action_group_add_actions (action_group,
                                  desktop_grid_entries,
                                  G_N_ELEMENTS (desktop_grid_entries),
                                  view);

    gtk_action_group_add_toggle_actions (action_group,
                                         desktop_grid_toggle_entries,
                                         G_N_ELEMENTS (desktop_grid_toggle_entries),
                                         view);

    gtk_action_group_add_radio_actions (action_group,
                                        desktop_size_radio_entries,
                                        G_N_ELEMENTS (desktop_size_radio_entries),
                                        -1,
                                        G_CALLBACK (action_desktop_size_callback),
                                        view);

    gtk_action_group_add_radio_actions (action_group,
                                        desktop_direction_radio_entries,
                                        G_N_ELEMENTS (desktop_direction_radio_entries),
                                        -1,
                                        G_CALLBACK (action_layout_direction_callback),
                                        view);

    gtk_action_group_add_radio_actions (action_group,
                                        desktop_sort_radio_entries,
                                        G_N_ELEMENTS (desktop_sort_radio_entries),
                                        -1,
                                        G_CALLBACK (action_sort_order_callback),
                                        view);

    gtk_ui_manager_insert_action_group (ui_manager, action_group, 0);
    g_object_unref (action_group); /* owned by ui manager */

	desktop_view->details->desktop_merge_id =
		gtk_ui_manager_add_ui_from_resource (ui_manager, "/org/superfiles/super-files-desktop-icon-grid-view-ui.xml", NULL);
}

static SuperFilesView *
super_files_desktop_icon_grid_view_create (SuperFilesWindowSlot *slot)
{
	SuperFilesIconView *view;

	view = g_object_new (SUPER_FILES_TYPE_DESKTOP_ICON_GRID_VIEW,
			     "window-slot", slot,
			     "supports-zooming", TRUE,
			     "supports-auto-layout", TRUE,
			     "is-desktop", TRUE,
			     "supports-keep-aligned", TRUE,
			     "supports-labels-beside-icons", FALSE,
			     NULL);
	return SUPER_FILES_VIEW (view);
}

static gboolean
super_files_desktop_icon_grid_view_supports_uri (const char *uri,
				   GFileType file_type,
				   const char *mime_type)
{
	if (g_str_has_prefix (uri, EEL_DESKTOP_URI)) {
		return TRUE;
	}

	return FALSE;
}

static SuperFilesViewInfo super_files_desktop_icon_grid_view = {
	(char *)SUPER_FILES_DESKTOP_ICON_GRID_VIEW_IID,
	(char *)"Desktop Grid View",
	(char *)"_Desktop",
	(char *)N_("The desktop view encountered an error."),
	(char *)N_("The desktop view encountered an error while starting up."),
	(char *)"Display this location with the desktop grid view.",
	super_files_desktop_icon_grid_view_create,
	super_files_desktop_icon_grid_view_supports_uri
};

void
super_files_desktop_icon_grid_view_register (void)
{
	super_files_desktop_icon_grid_view.error_label = _(super_files_desktop_icon_grid_view.error_label);
	super_files_desktop_icon_grid_view.startup_error_label = _(super_files_desktop_icon_grid_view.startup_error_label);

	super_files_view_factory_register (&super_files_desktop_icon_grid_view);
}

/* CHEATING: These should be part of SuperFilesIconView and our subclasses should implement it but only
 * one subclass will ever support it and we'll eventually get rid of the other */
GtkActionGroup *
super_files_desktop_icon_grid_view_get_action_group (SuperFilesDesktopIconGridView *view)
{
    return view->details->desktop_action_group;
}

void
super_files_desktop_icon_grid_view_set_grid_adjusts (SuperFilesDesktopIconGridView *view,
                                              gint                     h_adjust,
                                              gint                     v_adjust)
{
    SuperFilesIconContainer *container;
    SuperFilesFile *file;

    if (view->details->updating_menus) {
        return;
    }

    container = get_icon_container (view);
    clear_orphan_states (view);

    file = super_files_view_get_directory_as_file (SUPER_FILES_VIEW (view));

    super_files_icon_container_set_grid_adjusts (container, h_adjust, v_adjust);

    container->details->needs_resort = TRUE;
    container->details->auto_layout = TRUE;

    super_files_icon_view_set_directory_grid_adjusts (SUPER_FILES_ICON_VIEW (view),
                                               file,
                                               h_adjust,
                                               v_adjust);

    super_files_icon_container_redo_layout (container);

    super_files_view_update_menus (SUPER_FILES_VIEW (view));

    super_files_icon_container_store_layout_timestamps_now (get_icon_container (view));

}
