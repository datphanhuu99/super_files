/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-column-choose.h - A column chooser widget

   Copyright (C) 2004 Novell, Inc.

   The Gnome Library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public License as
   published by the Free Software Foundation; either version 2 of the
   License, or (at your option) any later version.

   The Gnome Library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with the Gnome Library; see the column COPYING.LIB.  If not,
   write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
   Boston, MA 02110-1335, USA.

   Authors: Dave Camp <dave@ximian.com>
*/

#ifndef SUPER_FILES_COLUMN_CHOOSER_H
#define SUPER_FILES_COLUMN_CHOOSER_H

#include <gtk/gtk.h>
#include <libsuper-files-private/super-files-file.h>

#define SUPER_FILES_TYPE_COLUMN_CHOOSER super_files_column_chooser_get_type()
#define SUPER_FILES_COLUMN_CHOOSER(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_COLUMN_CHOOSER, SuperFilesColumnChooser))
#define SUPER_FILES_COLUMN_CHOOSER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_COLUMN_CHOOSER, SuperFilesColumnChooserClass))
#define SUPER_FILES_IS_COLUMN_CHOOSER(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_COLUMN_CHOOSER))
#define SUPER_FILES_IS_COLUMN_CHOOSER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_COLUMN_CHOOSER))
#define SUPER_FILES_COLUMN_CHOOSER_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_COLUMN_CHOOSER, SuperFilesColumnChooserClass))

typedef struct _SuperFilesColumnChooserDetails SuperFilesColumnChooserDetails;

typedef struct {
	GtkBox parent;
	
	SuperFilesColumnChooserDetails *details;
} SuperFilesColumnChooser;

typedef struct {
        GtkBoxClass parent_slot;

	void (*changed) (SuperFilesColumnChooser *chooser);
	void (*use_default) (SuperFilesColumnChooser *chooser);
} SuperFilesColumnChooserClass;

GType      super_files_column_chooser_get_type            (void);
GtkWidget *super_files_column_chooser_new                 (SuperFilesFile *file);
void       super_files_column_chooser_set_settings    (SuperFilesColumnChooser   *chooser,
						    char                   **visible_columns, 
						    char                   **column_order);
void       super_files_column_chooser_get_settings    (SuperFilesColumnChooser *chooser,
						    char                  ***visible_columns, 
						    char                  ***column_order);

#endif /* SUPER_FILES_COLUMN_CHOOSER_H */
