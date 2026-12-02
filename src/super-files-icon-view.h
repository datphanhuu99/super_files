/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-icon-view.h - interface for icon view of directory.
 *
 * Copyright (C) 2000 Eazel, Inc.
 *
 * The Gnome Library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * The Gnome Library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with the Gnome Library; see the file COPYING.LIB.  If not,
 * write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Authors: John Sullivan <sullivan@eazel.com>
 *
 */

#ifndef SUPER_FILES_ICON_VIEW_H
#define SUPER_FILES_ICON_VIEW_H

#include "super-files-view.h"

typedef struct SuperFilesIconView SuperFilesIconView;
typedef struct SuperFilesIconViewClass SuperFilesIconViewClass;

#define SUPER_FILES_TYPE_ICON_VIEW super_files_icon_view_get_type()
#define SUPER_FILES_ICON_VIEW(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_ICON_VIEW, SuperFilesIconView))
#define SUPER_FILES_ICON_VIEW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_ICON_VIEW, SuperFilesIconViewClass))
#define SUPER_FILES_IS_ICON_VIEW(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_ICON_VIEW))
#define SUPER_FILES_IS_ICON_VIEW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_ICON_VIEW))
#define SUPER_FILES_ICON_VIEW_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_ICON_VIEW, SuperFilesIconViewClass))

#define SUPER_FILES_ICON_VIEW_ID "OAFIID:SuperFiles_File_Manager_Icon_View"
#define FM_COMPACT_VIEW_ID "OAFIID:SuperFiles_File_Manager_Compact_View"

typedef struct SuperFilesIconViewDetails SuperFilesIconViewDetails;

struct SuperFilesIconView {
	SuperFilesView parent;
	SuperFilesIconViewDetails *details;
};

struct SuperFilesIconViewClass {
	SuperFilesViewClass parent_class;

    gboolean use_grid_container;
};

/* GObject support */
GType   super_files_icon_view_get_type      (void);
int     super_files_icon_view_compare_files (SuperFilesIconView   *icon_view,
					  SuperFilesFile *a,
					  SuperFilesFile *b);
gboolean super_files_icon_view_is_compact   (SuperFilesIconView *icon_view);

void    super_files_icon_view_register         (void);
void    super_files_icon_view_compact_register (void);

SuperFilesIconContainer * super_files_icon_view_get_icon_container (SuperFilesIconView *view);

void    super_files_icon_view_set_sort_criterion_by_sort_type (SuperFilesIconView     *icon_view,
                                                        SuperFilesFileSortType  sort_type);
void    super_files_icon_view_set_directory_keep_aligned (SuperFilesIconView *icon_view,
                                                   SuperFilesFile *file,
                                                   gboolean keep_aligned);
gchar  *super_files_icon_view_get_directory_sort_by      (SuperFilesIconView *icon_view, SuperFilesFile *file);
gboolean super_files_icon_view_get_directory_sort_reversed (SuperFilesIconView *icon_view, SuperFilesFile *file);
void    super_files_icon_view_flip_sort_reversed (SuperFilesIconView *icon_view);
gboolean super_files_icon_view_set_sort_reversed (SuperFilesIconView *icon_view,
                                          gboolean      new_value,
                                          gboolean      set_metadata);
void   super_files_icon_view_set_directory_horizontal_layout (SuperFilesIconView *icon_view,
                                                       SuperFilesFile     *file,
                                                       gboolean      horizontal);
gboolean super_files_icon_view_get_directory_horizontal_layout (SuperFilesIconView *icon_view,
                                                         SuperFilesFile     *file);

void super_files_icon_view_set_directory_grid_adjusts (SuperFilesIconView *icon_view,
                                                SuperFilesFile     *file,
                                                gint          horizontal,
                                                gint          vertical);
void super_files_icon_view_get_directory_grid_adjusts (SuperFilesIconView *icon_view,
                                                SuperFilesFile     *file,
                                                gint         *horizontal,
                                                gint         *vertical);
#endif /* SUPER_FILES_ICON_VIEW_H */
