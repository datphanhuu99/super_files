/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-file-conflict-dialog: dialog that handles file conflicts
   during transfer operations.

   Copyright (C) 2008, Cosimo Cecchi

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2 of the
   License, or (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   General Public License for more details.
   
   You should have received a copy of the GNU General Public
   License along with this program; if not, write to the
   Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
   Boston, MA 02110-1335, USA.
   
   Authors: Cosimo Cecchi <cosimoc@gnome.org>
*/

#ifndef SUPER_FILES_FILE_CONFLICT_DIALOG_H
#define SUPER_FILES_FILE_CONFLICT_DIALOG_H

#include <glib-object.h>
#include <gio/gio.h>
#include <gtk/gtk.h>

#define SUPER_FILES_TYPE_FILE_CONFLICT_DIALOG \
	(super_files_file_conflict_dialog_get_type ())
#define SUPER_FILES_FILE_CONFLICT_DIALOG(o) \
	(G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_CONFLICT_DIALOG,\
				     SuperFilesFileConflictDialog))
#define SUPER_FILES_FILE_CONFLICT_DIALOG_CLASS(k) \
	(G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_CONFLICT_DIALOG,\
				 SuperFilesFileConflictDialogClass))
#define SUPER_FILES_IS_FILE_CONFLICT_DIALOG(o) \
	(G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_CONFLICT_DIALOG))
#define SUPER_FILES_IS_FILE_CONFLICT_DIALOG_CLASS(k) \
	(G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_CONFLICT_DIALOG))
#define SUPER_FILES_FILE_CONFLICT_DIALOG_GET_CLASS(o) \
	(G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_CONFLICT_DIALOG,\
				    SuperFilesFileConflictDialogClass))

typedef struct _SuperFilesFileConflictDialog        SuperFilesFileConflictDialog;
typedef struct _SuperFilesFileConflictDialogClass   SuperFilesFileConflictDialogClass;
typedef struct _SuperFilesFileConflictDialogDetails SuperFilesFileConflictDialogDetails;

struct _SuperFilesFileConflictDialog {
	GtkDialog parent;
	SuperFilesFileConflictDialogDetails *details;
};

struct _SuperFilesFileConflictDialogClass {
	GtkDialogClass parent_class;
};

enum
{
	CONFLICT_RESPONSE_SKIP = 1,
	CONFLICT_RESPONSE_AUTO_RENAME = 2,
	CONFLICT_RESPONSE_REPLACE = 3,
	CONFLICT_RESPONSE_RENAME = 4
};

GType super_files_file_conflict_dialog_get_type (void) G_GNUC_CONST;

GtkWidget* super_files_file_conflict_dialog_new              (GtkWindow *parent,
							   GFile *source,
							   GFile *destination,
							   GFile *dest_dir);
char*      super_files_file_conflict_dialog_get_new_name     (SuperFilesFileConflictDialog *dialog);
gboolean   super_files_file_conflict_dialog_get_apply_to_all (SuperFilesFileConflictDialog *dialog);

#endif /* SUPER_FILES_FILE_CONFLICT_DIALOG_H */
