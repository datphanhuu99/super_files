/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* fm-icon-view.h - interface for icon view of directory.

   Copyright (C) 2000 Eazel, Inc.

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
*/

#ifndef SUPER_FILES_DESKTOP_ICON_GRID_VIEW_H
#define SUPER_FILES_DESKTOP_ICON_GRID_VIEW_H

#include "super-files-icon-view.h"

#define SUPER_FILES_TYPE_DESKTOP_ICON_GRID_VIEW super_files_desktop_icon_grid_view_get_type()
#define SUPER_FILES_DESKTOP_ICON_GRID_VIEW(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_DESKTOP_ICON_GRID_VIEW, SuperFilesDesktopIconGridView))
#define SUPER_FILES_DESKTOP_ICON_GRID_VIEW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_DESKTOP_ICON_GRID_VIEW, SuperFilesDesktopIconGridViewClass))
#define SUPER_FILES_IS_DESKTOP_ICON_GRID_VIEW(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_DESKTOP_ICON_GRID_VIEW))
#define SUPER_FILES_IS_DESKTOP_ICON_GRID_VIEW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_DESKTOP_ICON_GRID_VIEW))
#define SUPER_FILES_DESKTOP_ICON_GRID_VIEW_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_DESKTOP_ICON_GRID_VIEW, SuperFilesDesktopIconGridViewClass))

typedef struct SuperFilesDesktopIconGridViewDetails SuperFilesDesktopIconGridViewDetails;
typedef struct {
	SuperFilesIconView parent;
	SuperFilesDesktopIconGridViewDetails *details;
} SuperFilesDesktopIconGridView;

typedef struct {
	SuperFilesIconViewClass parent_class;
} SuperFilesDesktopIconGridViewClass;

/* GObject support */
GType   super_files_desktop_icon_grid_view_get_type (void);
void super_files_desktop_icon_grid_view_register (void);
GtkActionGroup *super_files_desktop_icon_grid_view_get_action_group (SuperFilesDesktopIconGridView *view);
void super_files_desktop_icon_grid_view_set_grid_adjusts (SuperFilesDesktopIconGridView *view,
                                                   gint                     h_adjust,
                                                   gint                     v_adjust);

#endif /* SUPER_FILES_DESKTOP_ICON_GRID_VIEW_H */
