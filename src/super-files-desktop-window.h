/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/*
 * Super Files
 *
 * Copyright (C) 2000 Eazel, Inc.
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
 * Authors: Darin Adler <darin@bentspoon.com>
 */

/* super-files-desktop-window.h
 */

#ifndef SUPER_FILES_DESKTOP_WINDOW_H
#define SUPER_FILES_DESKTOP_WINDOW_H

#include "super-files-window.h"

#define SUPER_FILES_TYPE_DESKTOP_WINDOW super_files_desktop_window_get_type()
#define SUPER_FILES_DESKTOP_WINDOW(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_DESKTOP_WINDOW, SuperFilesDesktopWindow))
#define SUPER_FILES_DESKTOP_WINDOW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_DESKTOP_WINDOW, SuperFilesDesktopWindowClass))
#define SUPER_FILES_IS_DESKTOP_WINDOW(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_DESKTOP_WINDOW))
#define SUPER_FILES_IS_DESKTOP_WINDOW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_DESKTOP_WINDOW))
#define SUPER_FILES_DESKTOP_WINDOW_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_DESKTOP_WINDOW, SuperFilesDesktopWindowClass))

typedef struct SuperFilesDesktopWindowDetails SuperFilesDesktopWindowDetails;

typedef struct {
	SuperFilesWindow parent_spot;
	SuperFilesDesktopWindowDetails *details;
} SuperFilesDesktopWindow;

typedef struct {
	SuperFilesWindowClass parent_spot;
} SuperFilesDesktopWindowClass;

GType                  super_files_desktop_window_get_type            (void);
SuperFilesDesktopWindow     *super_files_desktop_window_new                 (gint monitor);
gboolean               super_files_desktop_window_loaded              (SuperFilesDesktopWindow *window);
gint                   super_files_desktop_window_get_monitor         (SuperFilesDesktopWindow *window);
void                   super_files_desktop_window_update_geometry     (SuperFilesDesktopWindow *window);
gboolean               super_files_desktop_window_get_grid_adjusts    (SuperFilesDesktopWindow *window,
                                                                gint              *h_adjust,
                                                                gint              *v_adjust);
gboolean               super_files_desktop_window_set_grid_adjusts    (SuperFilesDesktopWindow *window,
                                                                gint               h_adjust,
                                                                gint               v_adjust);
GtkActionGroup *       super_files_desktop_window_get_action_group (SuperFilesDesktopWindow *window);
#endif /* SUPER_FILES_DESKTOP_WINDOW_H */
