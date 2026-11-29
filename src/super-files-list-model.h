/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* fm-list-model.h - a GtkTreeModel for file lists. 

   Copyright (C) 2001, 2002 Anders Carlsson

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

   Authors: Anders Carlsson <andersca@gnu.org>
*/

#include <gtk/gtk.h>
#include <gdk/gdk.h>
#include <libsuper-files-private/super-files-file.h>
#include <libsuper-files-private/super-files-directory.h>
#include <libsuper-files-extension/super-files-column.h>

#ifndef SUPER_FILES_LIST_MODEL_H
#define SUPER_FILES_LIST_MODEL_H

#define SUPER_FILES_TYPE_LIST_MODEL super_files_list_model_get_type()
#define SUPER_FILES_LIST_MODEL(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_LIST_MODEL, SuperFilesListModel))
#define SUPER_FILES_LIST_MODEL_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_LIST_MODEL, SuperFilesListModelClass))
#define SUPER_FILES_IS_LIST_MODEL(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_LIST_MODEL))
#define SUPER_FILES_IS_LIST_MODEL_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_LIST_MODEL))
#define SUPER_FILES_LIST_MODEL_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_LIST_MODEL, SuperFilesListModelClass))

enum {
	SUPER_FILES_LIST_MODEL_FILE_COLUMN,
	SUPER_FILES_LIST_MODEL_SUBDIRECTORY_COLUMN,
	SUPER_FILES_LIST_MODEL_SMALLEST_ICON_COLUMN,
	SUPER_FILES_LIST_MODEL_SMALLER_ICON_COLUMN,
	SUPER_FILES_LIST_MODEL_SMALL_ICON_COLUMN,
	SUPER_FILES_LIST_MODEL_STANDARD_ICON_COLUMN,
	SUPER_FILES_LIST_MODEL_LARGE_ICON_COLUMN,
	SUPER_FILES_LIST_MODEL_LARGER_ICON_COLUMN,
	SUPER_FILES_LIST_MODEL_LARGEST_ICON_COLUMN,
	SUPER_FILES_LIST_MODEL_FILE_NAME_IS_EDITABLE_COLUMN,
    SUPER_FILES_LIST_MODEL_TEXT_WEIGHT_COLUMN,
    SUPER_FILES_LIST_MODEL_ICON_SHOWN,
	SUPER_FILES_LIST_MODEL_NUM_COLUMNS
};

typedef struct SuperFilesListModelDetails SuperFilesListModelDetails;

typedef struct SuperFilesListModel {
	GObject parent_instance;
	SuperFilesListModelDetails *details;
} SuperFilesListModel;

typedef struct {
	GObjectClass parent_class;

	void (* subdirectory_unloaded)(SuperFilesListModel *model,
				       SuperFilesDirectory *subdirectory);
} SuperFilesListModelClass;

GType    super_files_list_model_get_type                          (void);
gboolean super_files_list_model_add_file                          (SuperFilesListModel          *model,
								SuperFilesFile         *file,
								SuperFilesDirectory    *directory);
void     super_files_list_model_file_changed                      (SuperFilesListModel          *model,
								SuperFilesFile         *file,
								SuperFilesDirectory    *directory);
gboolean super_files_list_model_is_empty                          (SuperFilesListModel          *model);
guint    super_files_list_model_get_length                        (SuperFilesListModel          *model);
void     super_files_list_model_remove_file                       (SuperFilesListModel          *model,
								SuperFilesFile         *file,
								SuperFilesDirectory    *directory);
void     super_files_list_model_clear                             (SuperFilesListModel          *model);
gboolean super_files_list_model_get_tree_iter_from_file           (SuperFilesListModel          *model,
								SuperFilesFile         *file,
								SuperFilesDirectory    *directory,
								GtkTreeIter          *iter);
GList *  super_files_list_model_get_all_iters_for_file            (SuperFilesListModel          *model,
								SuperFilesFile         *file);
gboolean super_files_list_model_get_first_iter_for_file           (SuperFilesListModel          *model,
								SuperFilesFile         *file,
								GtkTreeIter          *iter);
void     super_files_list_model_set_should_sort_directories_first (SuperFilesListModel          *model,
								gboolean              sort_directories_first);
void     super_files_list_model_set_should_sort_favorites_first (SuperFilesListModel          *model,
								gboolean              sort_favorites_first);
int      super_files_list_model_get_sort_column_id_from_attribute (SuperFilesListModel *model,
								GQuark       attribute);
GQuark   super_files_list_model_get_attribute_from_sort_column_id (SuperFilesListModel *model,
								int sort_column_id);
void     super_files_list_model_sort_files                        (SuperFilesListModel *model,
								GList **files);

SuperFilesZoomLevel super_files_list_model_get_zoom_level_from_column_id (int               column);
int               super_files_list_model_get_column_id_from_zoom_level (SuperFilesZoomLevel zoom_level);

SuperFilesFile *    super_files_list_model_file_for_path (SuperFilesListModel *model, GtkTreePath *path);
gboolean          super_files_list_model_load_subdirectory (SuperFilesListModel *model, GtkTreePath *path, SuperFilesDirectory **directory);
void              super_files_list_model_unload_subdirectory (SuperFilesListModel *model, GtkTreeIter *iter);

void              super_files_list_model_set_drag_view (SuperFilesListModel *model,
						     GtkTreeView *view,
						     int begin_x, 
						     int begin_y);

GtkTargetList *   super_files_list_model_get_drag_target_list (void);

int               super_files_list_model_compare_func (SuperFilesListModel *model,
						    SuperFilesFile *file1,
						    SuperFilesFile *file2);


int               super_files_list_model_add_column (SuperFilesListModel *model,
						  SuperFilesColumn *column);
int               super_files_list_model_get_column_number (SuperFilesListModel *model,
							 const char *column_name);

void              super_files_list_model_subdirectory_done_loading (SuperFilesListModel       *model,
								 SuperFilesDirectory *directory);

void              super_files_list_model_set_highlight_for_files (SuperFilesListModel *model,
							       GList *files);

void              super_files_list_model_set_temporarily_disable_sort (SuperFilesListModel *model, gboolean disable);
gboolean          super_files_list_model_get_temporarily_disable_sort (SuperFilesListModel *model);
void              super_files_list_model_set_expanding                (SuperFilesListModel *model, SuperFilesDirectory *directory);
void              super_files_list_model_set_view_directory           (SuperFilesListModel *model, SuperFilesDirectory *dir);
void              super_files_list_model_set_expansion_enabled        (SuperFilesListModel *model, gboolean enabled);

void              super_files_list_model_set_filter_active           (SuperFilesListModel *model,
                                                               gboolean       active);
gboolean          super_files_list_model_get_filter_active           (SuperFilesListModel *model);

#endif /* SUPER_FILES_LIST_MODEL_H */
