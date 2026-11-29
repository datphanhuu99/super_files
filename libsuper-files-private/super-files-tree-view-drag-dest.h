/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/*
 * Super Files
 *
 * Copyright (C) 2002 Sun Microsystems, Inc.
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
 * 
 * Author: Dave Camp <dave@ximian.com>
 */

/* super-files-tree-view-drag-dest.h: Handles drag and drop for treeviews which
 *                                 contain a hierarchy of files
 */

#ifndef SUPER_FILES_TREE_VIEW_DRAG_DEST_H
#define SUPER_FILES_TREE_VIEW_DRAG_DEST_H

#include <gtk/gtk.h>

#include "super-files-file.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_TREE_VIEW_DRAG_DEST	(super_files_tree_view_drag_dest_get_type ())
#define SUPER_FILES_TREE_VIEW_DRAG_DEST(obj)		(G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_TREE_VIEW_DRAG_DEST, SuperFilesTreeViewDragDest))
#define SUPER_FILES_TREE_VIEW_DRAG_DEST_CLASS(klass)	(G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_TREE_VIEW_DRAG_DEST, SuperFilesTreeViewDragDestClass))
#define SUPER_FILES_IS_TREE_VIEW_DRAG_DEST(obj)		(G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_TREE_VIEW_DRAG_DEST))
#define SUPER_FILES_IS_TREE_VIEW_DRAG_DEST_CLASS(klass)	(G_TYPE_CLASS_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_TREE_VIEW_DRAG_DEST))

typedef struct _SuperFilesTreeViewDragDest        SuperFilesTreeViewDragDest;
typedef struct _SuperFilesTreeViewDragDestClass   SuperFilesTreeViewDragDestClass;
typedef struct _SuperFilesTreeViewDragDestDetails SuperFilesTreeViewDragDestDetails;

struct _SuperFilesTreeViewDragDest {
	GObject parent;
	
	SuperFilesTreeViewDragDestDetails *details;
};

struct _SuperFilesTreeViewDragDestClass {
	GObjectClass parent;
	
	char *(*get_root_uri) (SuperFilesTreeViewDragDest *dest);
	SuperFilesFile *(*get_file_for_path) (SuperFilesTreeViewDragDest *dest,
					    GtkTreePath *path);
	void (*move_copy_items) (SuperFilesTreeViewDragDest *dest,
				 const GList *item_uris,
				 const char *target_uri,
				 GdkDragAction action,
				 int x,
				 int y);
	void (* handle_netscape_url) (SuperFilesTreeViewDragDest *dest,
				 const char *url,
				 const char *target_uri,
				 GdkDragAction action,
				 int x,
				 int y);
	void (* handle_uri_list) (SuperFilesTreeViewDragDest *dest,
				  const char *uri_list,
				  const char *target_uri,
				  GdkDragAction action,
				  int x,
				  int y);
	void (* handle_text)    (SuperFilesTreeViewDragDest *dest,
				  const char *text,
				  const char *target_uri,
				  GdkDragAction action,
				  int x,
				  int y);
	void (* handle_raw)    (SuperFilesTreeViewDragDest *dest,
				  char *raw_data,
				  int length,
				  const char *target_uri,
				  const char *direct_save_uri,
				  GdkDragAction action,
				  int x,
				  int y);
};

GType                     super_files_tree_view_drag_dest_get_type (void);
SuperFilesTreeViewDragDest *super_files_tree_view_drag_dest_new      (GtkTreeView *tree_view, gboolean strict_drop);

G_END_DECLS

#endif
