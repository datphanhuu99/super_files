/* -*- Mode: C; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street - Suite 500, Boston, MA 02110-1335, USA.
 *
 */

#include "config.h"

#include <glib/gi18n.h>
#include <gtk/gtk.h>

#include "super-files-thumbnail-problem-bar.h"
#include "super-files-application.h"

#include "super-files-view.h"
#include <libsuper-files-private/super-files-file.h>

#define SUPER_FILES_THUMBNAIL_PROBLEM_BAR_GET_PRIVATE(o)\
	(G_TYPE_INSTANCE_GET_PRIVATE ((o), SUPER_FILES_TYPE_THUMBNAIL_PROBLEM_BAR, SuperFilesThumbnailProblemBarPrivate))

enum {
	PROP_VIEW = 1,
	NUM_PROPERTIES
};

enum {
    FIX_CACHE = 1,
    DISMISS
};

struct SuperFilesThumbnailProblemBarPrivate
{
	SuperFilesView *view;
	gulong selection_handler_id;
};

G_DEFINE_TYPE (SuperFilesThumbnailProblemBar, super_files_thumbnail_problem_bar, GTK_TYPE_INFO_BAR);

static void
thumbnail_problem_bar_response_cb (GtkInfoBar *infobar,
                                          gint  response_id,
                                      gpointer  user_data)
{
    SuperFilesThumbnailProblemBar *bar;

    bar = SUPER_FILES_THUMBNAIL_PROBLEM_BAR (infobar);

    switch (response_id) {
        case FIX_CACHE:
            g_spawn_command_line_sync ("sh -c \"pkexec super-files --fix-cache\"", NULL, NULL, NULL, NULL);
            super_files_application_check_thumbnail_cache (super_files_application_get_singleton ());
            super_files_window_slot_queue_reload (super_files_view_get_super_files_window_slot (bar->priv->view), FALSE);
            super_files_window_slot_check_bad_cache_bar (super_files_view_get_super_files_window_slot (bar->priv->view));
            break;
        case DISMISS:
            super_files_application_clear_cache_flag (super_files_application_get_singleton ());
            super_files_application_ignore_cache_problem (super_files_application_get_singleton ());
            gtk_widget_hide (GTK_WIDGET (infobar));
            break;
        default:
            break;
    }
}

static void
super_files_thumbnail_problem_bar_set_property (GObject      *object,
				 guint         prop_id,
				 const GValue *value,
				 GParamSpec   *pspec)
{
	SuperFilesThumbnailProblemBar *bar;

	bar = SUPER_FILES_THUMBNAIL_PROBLEM_BAR (object);

	switch (prop_id) {
    	case PROP_VIEW:
    		bar->priv->view = g_value_get_object (value);
    		break;
    	default:
    		G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
    		break;
    }
}

static void
super_files_thumbnail_problem_bar_constructed (GObject *obj)
{
    G_OBJECT_CLASS (super_files_thumbnail_problem_bar_parent_class)->constructed (obj);

    SuperFilesThumbnailProblemBar *bar = SUPER_FILES_THUMBNAIL_PROBLEM_BAR (obj);

    GtkWidget *content_area, *action_area;
    G_GNUC_UNUSED GtkWidget *w;
    GtkWidget *label;

    content_area = gtk_info_bar_get_content_area (GTK_INFO_BAR (bar));
    action_area = gtk_info_bar_get_action_area (GTK_INFO_BAR (bar));

    gtk_orientable_set_orientation (GTK_ORIENTABLE (action_area),
                                    GTK_ORIENTATION_HORIZONTAL);

    label = gtk_label_new (_("A problem has been detected with your thumbnail cache.  Fixing it will require administrative privileges."));

    /* w is useless - this method creates the widget and adds/refs it to the info bar at the same time */
    w = gtk_info_bar_add_button (GTK_INFO_BAR (bar),
                                 _("Fix now"),
                                 FIX_CACHE);
    w = gtk_info_bar_add_button (GTK_INFO_BAR (bar),
                                 _("Dismiss"),
                                 DISMISS);

    gtk_label_set_line_wrap (GTK_LABEL (label), TRUE);
    gtk_style_context_add_class (gtk_widget_get_style_context (label),
                     "super-files-cluebar-label");
    gtk_widget_show (label);
    gtk_container_add (GTK_CONTAINER (content_area), label);

    g_signal_connect (bar, "response",
              G_CALLBACK (thumbnail_problem_bar_response_cb), bar);
}

static void
super_files_thumbnail_problem_bar_class_init (SuperFilesThumbnailProblemBarClass *klass)
{
	GObjectClass *object_class;

	object_class = G_OBJECT_CLASS (klass);

	object_class->set_property = super_files_thumbnail_problem_bar_set_property;
    object_class->constructed = super_files_thumbnail_problem_bar_constructed;

	g_object_class_install_property (object_class,
					 PROP_VIEW,
					 g_param_spec_object ("view",
							      "view",
							      "the SuperFilesView",
							      SUPER_FILES_TYPE_VIEW,
							      G_PARAM_WRITABLE |
							      G_PARAM_CONSTRUCT_ONLY |
							      G_PARAM_STATIC_STRINGS));

	g_type_class_add_private (klass, sizeof (SuperFilesThumbnailProblemBarPrivate));
}

static void
super_files_thumbnail_problem_bar_init (SuperFilesThumbnailProblemBar *bar)
{
    bar->priv = SUPER_FILES_THUMBNAIL_PROBLEM_BAR_GET_PRIVATE (bar);
}

GtkWidget *
super_files_thumbnail_problem_bar_new (SuperFilesView *view)
{
return g_object_new (SUPER_FILES_TYPE_THUMBNAIL_PROBLEM_BAR,
                     "view", view,
                     NULL);
}
