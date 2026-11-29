/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* Super Files - Canvas item for floating selection.
 *
 * Copyright (C) 1997, 1998, 1999, 2000 Free Software Foundation
 * Copyright (C) 2011 Red Hat Inc.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Authors: Federico Mena <federico@nuclecu.unam.mx>
 *          Cosimo Cecchi <cosimoc@redhat.com>
 */

#ifndef __SUPER_FILES_SELECTION_CANVAS_ITEM_H__
#define __SUPER_FILES_SELECTION_CANVAS_ITEM_H__

#include <eel/eel-canvas.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_SELECTION_CANVAS_ITEM super_files_selection_canvas_item_get_type()
#define SUPER_FILES_SELECTION_CANVAS_ITEM(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_SELECTION_CANVAS_ITEM, SuperFilesSelectionCanvasItem))
#define SUPER_FILES_SELECTION_CANVAS_ITEM_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_SELECTION_CANVAS_ITEM, SuperFilesSelectionCanvasItemClass))
#define SUPER_FILES_IS_SELECTION_CANVAS_ITEM(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_SELECTION_CANVAS_ITEM))
#define SUPER_FILES_IS_SELECTION_CANVAS_ITEM_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_SELECTION_CANVAS_ITEM))
#define SUPER_FILES_SELECTION_CANVAS_ITEM_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_SELECTION_CANVAS_ITEM, SuperFilesSelectionCanvasItemClass))

typedef struct _SuperFilesSelectionCanvasItem SuperFilesSelectionCanvasItem;
typedef struct _SuperFilesSelectionCanvasItemClass SuperFilesSelectionCanvasItemClass;
typedef struct _SuperFilesSelectionCanvasItemDetails SuperFilesSelectionCanvasItemDetails;

struct _SuperFilesSelectionCanvasItem {
	EelCanvasItem item;
	SuperFilesSelectionCanvasItemDetails *priv;
	gpointer user_data;
};

struct _SuperFilesSelectionCanvasItemClass {
	EelCanvasItemClass parent_class;
};

/* GObject */
GType       super_files_selection_canvas_item_get_type                 (void);

void super_files_selection_canvas_item_fade_out (SuperFilesSelectionCanvasItem *self,
					      guint transition_time);

G_END_DECLS

#endif /* __SUPER_FILES_SELECTION_CANVAS_ITEM_H__ */
