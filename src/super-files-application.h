/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * super-files-application: main Super Files application class.
 *
 * Copyright (C) 2000 Red Hat, Inc.
 * Copyright (C) 2010 Cosimo Cecchi <cosimoc@gnome.org>
 *
 * Super Files is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * Super Files is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 */

#ifndef __SUPER_FILES_APPLICATION_H__
#define __SUPER_FILES_APPLICATION_H__

#include <gdk/gdk.h>
#include <gio/gio.h>
#include <gtk/gtk.h>

#include <libsuper-files-private/super-files-undo-manager.h>

#include "super-files-window.h"

#define SUPER_FILES_TYPE_APPLICATION super_files_application_get_type()
#define SUPER_FILES_APPLICATION(obj) (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_APPLICATION, SuperFilesApplication))
#define SUPER_FILES_APPLICATION_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_APPLICATION, SuperFilesApplicationClass))
#define SUPER_FILES_IS_APPLICATION(obj) (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_APPLICATION))
#define SUPER_FILES_IS_APPLICATION_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_APPLICATION))
#define SUPER_FILES_APPLICATION_GET_CLASS(obj) (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_APPLICATION, SuperFilesApplicationClass))

typedef struct _SuperFilesApplicationPriv SuperFilesApplicationPriv;
typedef struct SuperFilesApplicationClass SuperFilesApplicationClass;

typedef struct {
	GtkApplication parent;

	SuperFilesUndoManager *undo_manager;

	SuperFilesApplicationPriv *priv;
} SuperFilesApplication;

struct SuperFilesApplicationClass {
	GtkApplicationClass parent_class;

    void         (* continue_startup) (SuperFilesApplication *application);
    void         (* continue_quit) (SuperFilesApplication *application);

    void         (* open_location) (SuperFilesApplication *application,
                                    GFile *location,
                                    GFile *selection,
                                    const char *startup_id,
                                    const gboolean open_in_tabs);

    void         (* show_items)    (SuperFilesApplication *application,
                                    GFile          **uris,
                                    gint             n_uris,
                                    const char      *startup_id);

    SuperFilesWindow * (* create_window) (SuperFilesApplication *application,
                                    GdkScreen       *screen);

    void         (* notify_unmount_done) (SuperFilesApplication *application,
                                          const gchar *message);

    void         (* notify_unmount_show) (SuperFilesApplication *application,
                                          const gchar *message);

    void         (* close_all_windows)   (SuperFilesApplication *application);

};

GType super_files_application_get_type (void);
SuperFilesApplication *super_files_application_initialize_singleton (GType object_type,
                                                        const gchar *first_property_name,
                                                        ...);
SuperFilesApplication *super_files_application_get_singleton (void);
void super_files_application_quit (SuperFilesApplication *self);
SuperFilesWindow *     super_files_application_create_window (SuperFilesApplication *application,
                                                 GdkScreen           *screen);
void super_files_application_open_location (SuperFilesApplication *application,
                                     GFile *location,
                                     GFile *selection,
                                     const char *startup_id,
                                     const gboolean open_in_tabs);
void super_files_application_show_items    (SuperFilesApplication *application,
                                     GFile          **uris,
                                     gint             n_uris,
                                     const char      *startup_id);
void super_files_application_close_all_windows (SuperFilesApplication *self);

void super_files_application_notify_unmount_show (SuperFilesApplication *application,
                                               const gchar *message);

void super_files_application_notify_unmount_done (SuperFilesApplication *application,
                                               const gchar *message);
gboolean super_files_application_check_required_directory (SuperFilesApplication *application,
                                                    gchar           *path);
void super_files_application_check_thumbnail_cache (SuperFilesApplication *application);
gboolean super_files_application_get_cache_bad (SuperFilesApplication *application);
void super_files_application_clear_cache_flag (SuperFilesApplication *application);
void super_files_application_set_cache_flag (SuperFilesApplication *application);
void super_files_application_ignore_cache_problem (SuperFilesApplication *application);
gboolean super_files_application_get_cache_problem_ignored (SuperFilesApplication *application);
gboolean super_files_application_get_show_desktop (SuperFilesApplication *application);

#endif /* __SUPER_FILES_APPLICATION_H__ */
