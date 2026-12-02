/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/*
 * Super Files
 *
 * Super Files is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * Super Files is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 *
 */

/* super-files-blank-desktop-window.h
 */

#ifndef SUPER_FILES_BLANK_DESKTOP_WINDOW_H
#define SUPER_FILES_BLANK_DESKTOP_WINDOW_H

#include <gtk/gtk.h>

#include <libsuper-files-private/super-files-action-manager.h>

#define SUPER_FILES_TYPE_BLANK_DESKTOP_WINDOW super_files_blank_desktop_window_get_type()
#define SUPER_FILES_BLANK_DESKTOP_WINDOW(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_BLANK_DESKTOP_WINDOW, SuperFilesBlankDesktopWindow))
#define SUPER_FILES_BLANK_DESKTOP_WINDOW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_BLANK_DESKTOP_WINDOW, SuperFilesBlankDesktopWindowClass))
#define SUPER_FILES_IS_BLANK_DESKTOP_WINDOW(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_BLANK_DESKTOP_WINDOW))
#define SUPER_FILES_IS_BLANK_DESKTOP_WINDOW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_BLANK_DESKTOP_WINDOW))
#define SUPER_FILES_BLANK_DESKTOP_WINDOW_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_BLANK_DESKTOP_WINDOW, SuperFilesBlankDesktopWindowClass))

typedef struct SuperFilesBlankDesktopWindowDetails SuperFilesBlankDesktopWindowDetails;

typedef struct {
	GtkWindow parent_spot;
	SuperFilesBlankDesktopWindowDetails *details;
} SuperFilesBlankDesktopWindow;

typedef struct {
	GtkWindowClass parent_spot;

    void   (* plugin_manager)  (SuperFilesBlankDesktopWindow *window);
} SuperFilesBlankDesktopWindowClass;

GType                   super_files_blank_desktop_window_get_type            (void);
SuperFilesBlankDesktopWindow *super_files_blank_desktop_window_new                 (gint monitor);
SuperFilesActionManager      *super_files_desktop_manager_get_action_manager       (void);
void                    super_files_blank_desktop_window_update_geometry     (SuperFilesBlankDesktopWindow *window);

#endif /* SUPER_FILES_BLANK_DESKTOP_WINDOW_H */
