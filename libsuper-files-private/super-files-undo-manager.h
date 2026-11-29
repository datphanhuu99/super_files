/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* SuperFilesUndoManager - Manages undo and redo transactions.
 *                       This is the public interface used by the application.                      
 *
 * Copyright (C) 2000 Eazel, Inc.
 *
 * Author: Gene Z. Ragan <gzr@eazel.com>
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

#ifndef SUPER_FILES_UNDO_MANAGER_H
#define SUPER_FILES_UNDO_MANAGER_H

#include <libsuper-files-private/super-files-undo.h>

#define SUPER_FILES_TYPE_UNDO_MANAGER super_files_undo_manager_get_type()
#define SUPER_FILES_UNDO_MANAGER(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_UNDO_MANAGER, SuperFilesUndoManager))
#define SUPER_FILES_UNDO_MANAGER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_UNDO_MANAGER, SuperFilesUndoManagerClass))
#define SUPER_FILES_IS_UNDO_MANAGER(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_UNDO_MANAGER))
#define SUPER_FILES_IS_UNDO_MANAGER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_UNDO_MANAGER))
#define SUPER_FILES_UNDO_MANAGER_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_UNDO_MANAGER, SuperFilesUndoManagerClass))
	
typedef struct SuperFilesUndoManagerDetails SuperFilesUndoManagerDetails;

typedef struct {
	GObject parent;
	SuperFilesUndoManagerDetails *details;
} SuperFilesUndoManager;

typedef struct {
	GObjectClass parent_slot;
	void (* changed) (GObject *object, gpointer data);
} SuperFilesUndoManagerClass;

GType                super_files_undo_manager_get_type                           (void);
SuperFilesUndoManager *super_files_undo_manager_new                                (void);

/* Undo operations. */
void                 super_files_undo_manager_undo                               (SuperFilesUndoManager *undo_manager);

/* Attach the undo manager to a Gtk object so that object and the widgets inside it can participate in undo. */
void                 super_files_undo_manager_attach                             (SuperFilesUndoManager *manager,
									       GObject             *object);

void		super_files_undo_manager_append (SuperFilesUndoManager *manager,
					      SuperFilesUndoTransaction *transaction);
void            super_files_undo_manager_forget (SuperFilesUndoManager *manager,
					      SuperFilesUndoTransaction *transaction);

#endif /* SUPER_FILES_UNDO_MANAGER_H */
