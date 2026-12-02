/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* Super Files - Icon canvas item class for icon container.
 *
 * Copyright (C) 2000 Eazel, Inc.
 *
 * Author: Andy Hertzfeld <andy@eazel.com>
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
 */

#ifndef SUPER_FILES_ICON_CANVAS_ITEM_H
#define SUPER_FILES_ICON_CANVAS_ITEM_H

#include <eel/eel-canvas.h>
#include <eel/eel-art-extensions.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_ICON_CANVAS_ITEM super_files_icon_canvas_item_get_type()
#define SUPER_FILES_ICON_CANVAS_ITEM(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_ICON_CANVAS_ITEM, SuperFilesIconCanvasItem))
#define SUPER_FILES_ICON_CANVAS_ITEM_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_ICON_CANVAS_ITEM, SuperFilesIconCanvasItemClass))
#define SUPER_FILES_IS_ICON_CANVAS_ITEM(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_ICON_CANVAS_ITEM))
#define SUPER_FILES_IS_ICON_CANVAS_ITEM_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_ICON_CANVAS_ITEM))
#define SUPER_FILES_ICON_CANVAS_ITEM_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_ICON_CANVAS_ITEM, SuperFilesIconCanvasItemClass))

typedef struct SuperFilesIconCanvasItem SuperFilesIconCanvasItem;
typedef struct SuperFilesIconCanvasItemClass SuperFilesIconCanvasItemClass;
typedef struct SuperFilesIconCanvasItemDetails SuperFilesIconCanvasItemDetails;

struct SuperFilesIconCanvasItem {
	EelCanvasItem item;
	SuperFilesIconCanvasItemDetails *details;
	gpointer user_data;
};

struct SuperFilesIconCanvasItemClass {
	EelCanvasItemClass parent_class;
};

/* not namespaced due to their length */
typedef enum {
	BOUNDS_USAGE_FOR_LAYOUT,
	BOUNDS_USAGE_FOR_ENTIRE_ITEM,
	BOUNDS_USAGE_FOR_DISPLAY
} SuperFilesIconCanvasItemBoundsUsage;

/* GObject */
GType       super_files_icon_canvas_item_get_type                 (void);

/* attributes */
void        super_files_icon_canvas_item_set_image                (SuperFilesIconCanvasItem       *item,
								GdkPixbuf                    *image);
cairo_surface_t* super_files_icon_canvas_item_get_drag_surface    (SuperFilesIconCanvasItem       *item);
void        super_files_icon_canvas_item_set_emblems              (SuperFilesIconCanvasItem       *item,
								GList                        *emblem_pixbufs);
void        super_files_icon_canvas_item_set_show_stretch_handles (SuperFilesIconCanvasItem       *item,
								gboolean                      show_stretch_handles);
double      super_files_icon_canvas_item_get_max_text_width       (SuperFilesIconCanvasItem       *item);
const char *super_files_icon_canvas_item_get_editable_text        (SuperFilesIconCanvasItem       *icon_item);
void        super_files_icon_canvas_item_set_renaming             (SuperFilesIconCanvasItem       *icon_item,
								gboolean                      state);

/* geometry and hit testing */
gboolean    super_files_icon_canvas_item_hit_test_rectangle       (SuperFilesIconCanvasItem       *item,
								EelIRect                      canvas_rect);
gboolean    super_files_icon_canvas_item_hit_test_stretch_handles (SuperFilesIconCanvasItem       *item,
								gdouble                       world_x,
								gdouble                       world_y,
								GtkCornerType                *corner);
void        super_files_icon_canvas_item_invalidate_label         (SuperFilesIconCanvasItem       *item);
void        super_files_icon_canvas_item_invalidate_label_size    (SuperFilesIconCanvasItem       *item);
EelDRect    super_files_icon_canvas_item_get_icon_rectangle       (const SuperFilesIconCanvasItem *item);
EelDRect    super_files_icon_canvas_item_get_text_rectangle       (SuperFilesIconCanvasItem       *item,
								gboolean                      for_layout);
void        super_files_icon_canvas_item_get_icon_canvas_rectangle (SuperFilesIconCanvasItem *item,
                                                             EelIRect *rect);
void        super_files_icon_canvas_item_get_bounds_for_layout    (SuperFilesIconCanvasItem       *item,
								double *x1, double *y1, double *x2, double *y2);
void        super_files_icon_canvas_item_get_bounds_for_entire_item (SuperFilesIconCanvasItem       *item,
								  double *x1, double *y1, double *x2, double *y2);
void        super_files_icon_canvas_item_update_bounds            (SuperFilesIconCanvasItem       *item,
								double i2w_dx, double i2w_dy);
void        super_files_icon_canvas_item_set_is_visible           (SuperFilesIconCanvasItem       *item,
								gboolean                      visible);
/* whether the entire label text must be visible at all times */
void        super_files_icon_canvas_item_set_entire_text          (SuperFilesIconCanvasItem       *icon_item,
								gboolean                      entire_text);
gint        super_files_icon_canvas_item_get_fixed_text_height_for_layout (SuperFilesIconCanvasItem *item);
G_END_DECLS

#endif /* SUPER_FILES_ICON_CANVAS_ITEM_H */
