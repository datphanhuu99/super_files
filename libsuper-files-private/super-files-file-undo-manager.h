/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-file-undo-manager.h - Manages the undo/redo stack
 *
 * Copyright (C) 2007-2011 Amos Brocco
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Author: Amos Brocco <amos.brocco@gmail.com>
 */

#ifndef __SUPER_FILES_FILE_UNDO_MANAGER_H__
#define __SUPER_FILES_FILE_UNDO_MANAGER_H__

#include <glib.h>
#include <glib-object.h>
#include <gtk/gtk.h>
#include <gio/gio.h>

#include <libsuper-files-private/super-files-file-undo-operations.h>

typedef struct _SuperFilesFileUndoManager SuperFilesFileUndoManager;
typedef struct _SuperFilesFileUndoManagerClass SuperFilesFileUndoManagerClass;
typedef struct _SuperFilesFileUndoManagerPrivate SuperFilesFileUndoManagerPrivate;

#define SUPER_FILES_TYPE_FILE_UNDO_MANAGER\
	(super_files_file_undo_manager_get_type())
#define SUPER_FILES_FILE_UNDO_MANAGER(object)\
	(G_TYPE_CHECK_INSTANCE_CAST((object), SUPER_FILES_TYPE_FILE_UNDO_MANAGER,\
				    SuperFilesFileUndoManager))
#define SUPER_FILES_FILE_UNDO_MANAGER_CLASS(klass)\
	(G_TYPE_CHECK_CLASS_CAST((klass), SUPER_FILES_TYPE_FILE_UNDO_MANAGER,\
				 SuperFilesFileUndoManagerClass))
#define SUPER_FILES_IS_FILE_UNDO_MANAGER(object)\
	(G_TYPE_CHECK_INSTANCE_TYPE((object), SUPER_FILES_TYPE_FILE_UNDO_MANAGER))
#define SUPER_FILES_IS_FILE_UNDO_MANAGER_CLASS(klass)\
	(G_TYPE_CHECK_CLASS_TYPE((klass), SUPER_FILES_TYPE_FILE_UNDO_MANAGER))
#define SUPER_FILES_FILE_UNDO_MANAGER_GET_CLASS(object)\
	(G_TYPE_INSTANCE_GET_CLASS((object), SUPER_FILES_TYPE_FILE_UNDO_MANAGER,\
				   SuperFilesFileUndoManagerClass))

typedef enum {
	SUPER_FILES_FILE_UNDO_MANAGER_STATE_NONE,
	SUPER_FILES_FILE_UNDO_MANAGER_STATE_UNDO,
	SUPER_FILES_FILE_UNDO_MANAGER_STATE_REDO
} SuperFilesFileUndoManagerState;

struct _SuperFilesFileUndoManager {
	GObject parent_instance;

	/* < private > */
	SuperFilesFileUndoManagerPrivate* priv;
};

struct _SuperFilesFileUndoManagerClass {
	GObjectClass parent_class;
};

GType super_files_file_undo_manager_get_type (void) G_GNUC_CONST;

SuperFilesFileUndoManager * super_files_file_undo_manager_get (void);

void super_files_file_undo_manager_set_action (SuperFilesFileUndoInfo *info);
SuperFilesFileUndoInfo *super_files_file_undo_manager_get_action (void);

SuperFilesFileUndoManagerState super_files_file_undo_manager_get_state (void);

void super_files_file_undo_manager_undo (GtkWindow *parent_window);
void super_files_file_undo_manager_redo (GtkWindow *parent_window);

void super_files_file_undo_manager_push_flag (void);
gboolean super_files_file_undo_manager_pop_flag (void);

#endif /* __SUPER_FILES_FILE_UNDO_MANAGER_H__ */
