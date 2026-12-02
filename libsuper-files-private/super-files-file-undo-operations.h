/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-file-undo-operations.h - Manages undo/redo of file operations
 *
 * Copyright (C) 2007-2011 Amos Brocco
 * Copyright (C) 2010 Red Hat, Inc.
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
 * Authors: Amos Brocco <amos.brocco@gmail.com>
 *          Cosimo Cecchi <cosimoc@redhat.com>
 *
 */

#ifndef __SUPER_FILES_FILE_UNDO_OPERATIONS_H__
#define __SUPER_FILES_FILE_UNDO_OPERATIONS_H__

#include <gio/gio.h>
#include <gtk/gtk.h>

typedef enum {
	SUPER_FILES_FILE_UNDO_OP_COPY,
	SUPER_FILES_FILE_UNDO_OP_DUPLICATE,
	SUPER_FILES_FILE_UNDO_OP_MOVE,
	SUPER_FILES_FILE_UNDO_OP_RENAME,
	SUPER_FILES_FILE_UNDO_OP_CREATE_EMPTY_FILE,
	SUPER_FILES_FILE_UNDO_OP_CREATE_FILE_FROM_TEMPLATE,
	SUPER_FILES_FILE_UNDO_OP_CREATE_FOLDER,
	SUPER_FILES_FILE_UNDO_OP_MOVE_TO_TRASH,
	SUPER_FILES_FILE_UNDO_OP_RESTORE_FROM_TRASH,
	SUPER_FILES_FILE_UNDO_OP_CREATE_LINK,
	SUPER_FILES_FILE_UNDO_OP_RECURSIVE_SET_PERMISSIONS,
	SUPER_FILES_FILE_UNDO_OP_SET_PERMISSIONS,
	SUPER_FILES_FILE_UNDO_OP_CHANGE_GROUP,
	SUPER_FILES_FILE_UNDO_OP_CHANGE_OWNER,
	SUPER_FILES_FILE_UNDO_OP_NUM_TYPES,
} SuperFilesFileUndoOp;

#define SUPER_FILES_TYPE_FILE_UNDO_INFO         (super_files_file_undo_info_get_type ())
#define SUPER_FILES_FILE_UNDO_INFO(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO, SuperFilesFileUndoInfo))
#define SUPER_FILES_FILE_UNDO_INFO_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_UNDO_INFO, SuperFilesFileUndoInfoClass))
#define SUPER_FILES_IS_FILE_UNDO_INFO(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO))
#define SUPER_FILES_IS_FILE_UNDO_INFO_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_UNDO_INFO))
#define SUPER_FILES_FILE_UNDO_INFO_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO, SuperFilesFileUndoInfoClass))

typedef struct _SuperFilesFileUndoInfo      SuperFilesFileUndoInfo;
typedef struct _SuperFilesFileUndoInfoClass SuperFilesFileUndoInfoClass;
typedef struct _SuperFilesFileUndoInfoDetails SuperFilesFileUndoInfoDetails;

struct _SuperFilesFileUndoInfo {
	GObject parent;
	SuperFilesFileUndoInfoDetails *priv;
};

struct _SuperFilesFileUndoInfoClass {
	GObjectClass parent_class;

	void (* undo_func) (SuperFilesFileUndoInfo *self,
			    GtkWindow            *parent_window);
	void (* redo_func) (SuperFilesFileUndoInfo *self,
			    GtkWindow            *parent_window);

	void (* strings_func) (SuperFilesFileUndoInfo *self,
			       gchar **undo_label,
			       gchar **undo_description,
			       gchar **redo_label,
			       gchar **redo_description);
};

GType super_files_file_undo_info_get_type (void) G_GNUC_CONST;

void super_files_file_undo_info_apply_async (SuperFilesFileUndoInfo *self,
					  gboolean undo,
					  GtkWindow *parent_window,
					  GAsyncReadyCallback callback,
					  gpointer user_data);
gboolean super_files_file_undo_info_apply_finish (SuperFilesFileUndoInfo *self,
					       GAsyncResult *res,
					       gboolean *user_cancel,
					       GError **error);

void super_files_file_undo_info_get_strings (SuperFilesFileUndoInfo *self,
					  gchar **undo_label,
					  gchar **undo_description,
					  gchar **redo_label,
					  gchar **redo_description);

/* copy/move/duplicate/link/restore from trash */
#define SUPER_FILES_TYPE_FILE_UNDO_INFO_EXT         (super_files_file_undo_info_ext_get_type ())
#define SUPER_FILES_FILE_UNDO_INFO_EXT(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_EXT, SuperFilesFileUndoInfoExt))
#define SUPER_FILES_FILE_UNDO_INFO_EXT_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_EXT, SuperFilesFileUndoInfoExtClass))
#define SUPER_FILES_IS_FILE_UNDO_INFO_EXT(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_EXT))
#define SUPER_FILES_IS_FILE_UNDO_INFO_EXT_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_EXT))
#define SUPER_FILES_FILE_UNDO_INFO_EXT_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_EXT, SuperFilesFileUndoInfoExtClass))

typedef struct _SuperFilesFileUndoInfoExt      SuperFilesFileUndoInfoExt;
typedef struct _SuperFilesFileUndoInfoExtClass SuperFilesFileUndoInfoExtClass;
typedef struct _SuperFilesFileUndoInfoExtDetails SuperFilesFileUndoInfoExtDetails;

struct _SuperFilesFileUndoInfoExt {
	SuperFilesFileUndoInfo parent;
	SuperFilesFileUndoInfoExtDetails *priv;
};

struct _SuperFilesFileUndoInfoExtClass {
	SuperFilesFileUndoInfoClass parent_class;
};

GType super_files_file_undo_info_ext_get_type (void) G_GNUC_CONST;
SuperFilesFileUndoInfo *super_files_file_undo_info_ext_new (SuperFilesFileUndoOp op_type,
						       gint item_count,
						       GFile *src_dir,
						       GFile *target_dir);
void super_files_file_undo_info_ext_add_origin_target_pair (SuperFilesFileUndoInfoExt *self,
							 GFile                   *origin,
							 GFile                   *target);

/* create new file/folder */
#define SUPER_FILES_TYPE_FILE_UNDO_INFO_CREATE         (super_files_file_undo_info_create_get_type ())
#define SUPER_FILES_FILE_UNDO_INFO_CREATE(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_CREATE, SuperFilesFileUndoInfoCreate))
#define SUPER_FILES_FILE_UNDO_INFO_CREATE_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_CREATE, SuperFilesFileUndoInfoCreateClass))
#define SUPER_FILES_IS_FILE_UNDO_INFO_CREATE(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_CREATE))
#define SUPER_FILES_IS_FILE_UNDO_INFO_CREATE_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_CREATE))
#define SUPER_FILES_FILE_UNDO_INFO_CREATE_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_CREATE, SuperFilesFileUndoInfoCreateClass))

typedef struct _SuperFilesFileUndoInfoCreate      SuperFilesFileUndoInfoCreate;
typedef struct _SuperFilesFileUndoInfoCreateClass SuperFilesFileUndoInfoCreateClass;
typedef struct _SuperFilesFileUndoInfoCreateDetails SuperFilesFileUndoInfoCreateDetails;

struct _SuperFilesFileUndoInfoCreate {
	SuperFilesFileUndoInfo parent;
	SuperFilesFileUndoInfoCreateDetails *priv;
};

struct _SuperFilesFileUndoInfoCreateClass {
	SuperFilesFileUndoInfoClass parent_class;
};

GType super_files_file_undo_info_create_get_type (void) G_GNUC_CONST;
SuperFilesFileUndoInfo *super_files_file_undo_info_create_new (SuperFilesFileUndoOp op_type);
void super_files_file_undo_info_create_set_data (SuperFilesFileUndoInfoCreate *self,
					      GFile                      *file,
					      const char                 *template,
					      gint                        length);

/* rename */
#define SUPER_FILES_TYPE_FILE_UNDO_INFO_RENAME         (super_files_file_undo_info_rename_get_type ())
#define SUPER_FILES_FILE_UNDO_INFO_RENAME(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_RENAME, SuperFilesFileUndoInfoRename))
#define SUPER_FILES_FILE_UNDO_INFO_RENAME_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_RENAME, SuperFilesFileUndoInfoRenameClass))
#define SUPER_FILES_IS_FILE_UNDO_INFO_RENAME(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_RENAME))
#define SUPER_FILES_IS_FILE_UNDO_INFO_RENAME_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_RENAME))
#define SUPER_FILES_FILE_UNDO_INFO_RENAME_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_RENAME, SuperFilesFileUndoInfoRenameClass))

typedef struct _SuperFilesFileUndoInfoRename      SuperFilesFileUndoInfoRename;
typedef struct _SuperFilesFileUndoInfoRenameClass SuperFilesFileUndoInfoRenameClass;
typedef struct _SuperFilesFileUndoInfoRenameDetails SuperFilesFileUndoInfoRenameDetails;

struct _SuperFilesFileUndoInfoRename {
	SuperFilesFileUndoInfo parent;
	SuperFilesFileUndoInfoRenameDetails *priv;
};

struct _SuperFilesFileUndoInfoRenameClass {
	SuperFilesFileUndoInfoClass parent_class;
};

GType super_files_file_undo_info_rename_get_type (void) G_GNUC_CONST;
SuperFilesFileUndoInfo *super_files_file_undo_info_rename_new (void);
void super_files_file_undo_info_rename_set_data_pre (SuperFilesFileUndoInfoRename *self,
						  GFile                      *old_file,
						  gchar                      *old_display_name,
						  gchar                      *new_display_name);
void super_files_file_undo_info_rename_set_data_post (SuperFilesFileUndoInfoRename *self,
						   GFile                      *new_file);

/* trash */
#define SUPER_FILES_TYPE_FILE_UNDO_INFO_TRASH         (super_files_file_undo_info_trash_get_type ())
#define SUPER_FILES_FILE_UNDO_INFO_TRASH(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_TRASH, SuperFilesFileUndoInfoTrash))
#define SUPER_FILES_FILE_UNDO_INFO_TRASH_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_TRASH, SuperFilesFileUndoInfoTrashClass))
#define SUPER_FILES_IS_FILE_UNDO_INFO_TRASH(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_TRASH))
#define SUPER_FILES_IS_FILE_UNDO_INFO_TRASH_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_TRASH))
#define SUPER_FILES_FILE_UNDO_INFO_TRASH_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_TRASH, SuperFilesFileUndoInfoTrashClass))

typedef struct _SuperFilesFileUndoInfoTrash      SuperFilesFileUndoInfoTrash;
typedef struct _SuperFilesFileUndoInfoTrashClass SuperFilesFileUndoInfoTrashClass;
typedef struct _SuperFilesFileUndoInfoTrashDetails SuperFilesFileUndoInfoTrashDetails;

struct _SuperFilesFileUndoInfoTrash {
	SuperFilesFileUndoInfo parent;
	SuperFilesFileUndoInfoTrashDetails *priv;
};

struct _SuperFilesFileUndoInfoTrashClass {
	SuperFilesFileUndoInfoClass parent_class;
};

GType super_files_file_undo_info_trash_get_type (void) G_GNUC_CONST;
SuperFilesFileUndoInfo *super_files_file_undo_info_trash_new (gint item_count);
void super_files_file_undo_info_trash_add_file (SuperFilesFileUndoInfoTrash *self,
					     GFile                     *file);

/* recursive permissions */
#define SUPER_FILES_TYPE_FILE_UNDO_INFO_REC_PERMISSIONS         (super_files_file_undo_info_rec_permissions_get_type ())
#define SUPER_FILES_FILE_UNDO_INFO_REC_PERMISSIONS(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_REC_PERMISSIONS, SuperFilesFileUndoInfoRecPermissions))
#define SUPER_FILES_FILE_UNDO_INFO_REC_PERMISSIONS_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_REC_PERMISSIONS, SuperFilesFileUndoInfoRecPermissionsClass))
#define SUPER_FILES_IS_FILE_UNDO_INFO_REC_PERMISSIONS(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_REC_PERMISSIONS))
#define SUPER_FILES_IS_FILE_UNDO_INFO_REC_PERMISSIONS_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_REC_PERMISSIONS))
#define SUPER_FILES_FILE_UNDO_INFO_REC_PERMISSIONS_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_REC_PERMISSIONS, SuperFilesFileUndoInfoRecPermissionsClass))

typedef struct _SuperFilesFileUndoInfoRecPermissions      SuperFilesFileUndoInfoRecPermissions;
typedef struct _SuperFilesFileUndoInfoRecPermissionsClass SuperFilesFileUndoInfoRecPermissionsClass;
typedef struct _SuperFilesFileUndoInfoRecPermissionsDetails SuperFilesFileUndoInfoRecPermissionsDetails;

struct _SuperFilesFileUndoInfoRecPermissions {
	SuperFilesFileUndoInfo parent;
	SuperFilesFileUndoInfoRecPermissionsDetails *priv;
};

struct _SuperFilesFileUndoInfoRecPermissionsClass {
	SuperFilesFileUndoInfoClass parent_class;
};

GType super_files_file_undo_info_rec_permissions_get_type (void) G_GNUC_CONST;
SuperFilesFileUndoInfo *super_files_file_undo_info_rec_permissions_new (GFile   *dest,
								   guint32 file_permissions,
								   guint32 file_mask,
								   guint32 dir_permissions,
								   guint32 dir_mask);
void super_files_file_undo_info_rec_permissions_add_file (SuperFilesFileUndoInfoRecPermissions *self,
						       GFile                              *file,
						       guint32                             permission);

/* single file change permissions */
#define SUPER_FILES_TYPE_FILE_UNDO_INFO_PERMISSIONS         (super_files_file_undo_info_permissions_get_type ())
#define SUPER_FILES_FILE_UNDO_INFO_PERMISSIONS(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_PERMISSIONS, SuperFilesFileUndoInfoPermissions))
#define SUPER_FILES_FILE_UNDO_INFO_PERMISSIONS_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_PERMISSIONS, SuperFilesFileUndoInfoPermissionsClass))
#define SUPER_FILES_IS_FILE_UNDO_INFO_PERMISSIONS(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_PERMISSIONS))
#define SUPER_FILES_IS_FILE_UNDO_INFO_PERMISSIONS_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_PERMISSIONS))
#define SUPER_FILES_FILE_UNDO_INFO_PERMISSIONS_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_PERMISSIONS, SuperFilesFileUndoInfoPermissionsClass))

typedef struct _SuperFilesFileUndoInfoPermissions      SuperFilesFileUndoInfoPermissions;
typedef struct _SuperFilesFileUndoInfoPermissionsClass SuperFilesFileUndoInfoPermissionsClass;
typedef struct _SuperFilesFileUndoInfoPermissionsDetails SuperFilesFileUndoInfoPermissionsDetails;

struct _SuperFilesFileUndoInfoPermissions {
	SuperFilesFileUndoInfo parent;
	SuperFilesFileUndoInfoPermissionsDetails *priv;
};

struct _SuperFilesFileUndoInfoPermissionsClass {
	SuperFilesFileUndoInfoClass parent_class;
};

GType super_files_file_undo_info_permissions_get_type (void) G_GNUC_CONST;
SuperFilesFileUndoInfo *super_files_file_undo_info_permissions_new (GFile   *file,
							       guint32  current_permissions,
							       guint32  new_permissions);

/* group and owner change */
#define SUPER_FILES_TYPE_FILE_UNDO_INFO_OWNERSHIP         (super_files_file_undo_info_ownership_get_type ())
#define SUPER_FILES_FILE_UNDO_INFO_OWNERSHIP(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_OWNERSHIP, SuperFilesFileUndoInfoOwnership))
#define SUPER_FILES_FILE_UNDO_INFO_OWNERSHIP_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_OWNERSHIP, SuperFilesFileUndoInfoOwnershipClass))
#define SUPER_FILES_IS_FILE_UNDO_INFO_OWNERSHIP(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_OWNERSHIP))
#define SUPER_FILES_IS_FILE_UNDO_INFO_OWNERSHIP_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_FILE_UNDO_INFO_OWNERSHIP))
#define SUPER_FILES_FILE_UNDO_INFO_OWNERSHIP_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_FILE_UNDO_INFO_OWNERSHIP, SuperFilesFileUndoInfoOwnershipClass))

typedef struct _SuperFilesFileUndoInfoOwnership      SuperFilesFileUndoInfoOwnership;
typedef struct _SuperFilesFileUndoInfoOwnershipClass SuperFilesFileUndoInfoOwnershipClass;
typedef struct _SuperFilesFileUndoInfoOwnershipDetails SuperFilesFileUndoInfoOwnershipDetails;

struct _SuperFilesFileUndoInfoOwnership {
	SuperFilesFileUndoInfo parent;
	SuperFilesFileUndoInfoOwnershipDetails *priv;
};

struct _SuperFilesFileUndoInfoOwnershipClass {
	SuperFilesFileUndoInfoClass parent_class;
};

GType super_files_file_undo_info_ownership_get_type (void) G_GNUC_CONST;
SuperFilesFileUndoInfo *super_files_file_undo_info_ownership_new (SuperFilesFileUndoOp  op_type,
							     GFile              *file,
							     const char         *current_data,
							     const char         *new_data);

#endif /* __SUPER_FILES_FILE_UNDO_OPERATIONS_H__ */
