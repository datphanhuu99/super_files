/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-vfs-file.h: Subclass of SuperFilesFile to implement the
   the case of a VFS file.
 
   Copyright (C) 1999, 2000 Eazel, Inc.
  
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
  
   Author: Darin Adler <darin@bentspoon.com>
*/

#ifndef SUPER_FILES_VFS_FILE_H
#define SUPER_FILES_VFS_FILE_H

#include <libsuper-files-private/super-files-file.h>

#define SUPER_FILES_TYPE_VFS_FILE super_files_vfs_file_get_type()
#define SUPER_FILES_VFS_FILE(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_VFS_FILE, SuperFilesVFSFile))
#define SUPER_FILES_VFS_FILE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_VFS_FILE, SuperFilesVFSFileClass))
#define SUPER_FILES_IS_VFS_FILE(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_VFS_FILE))
#define SUPER_FILES_IS_VFS_FILE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_VFS_FILE))
#define SUPER_FILES_VFS_FILE_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_VFS_FILE, SuperFilesVFSFileClass))

typedef struct SuperFilesVFSFileDetails SuperFilesVFSFileDetails;

typedef struct {
	SuperFilesFile parent_slot;
} SuperFilesVFSFile;

typedef struct {
	SuperFilesFileClass parent_slot;
} SuperFilesVFSFileClass;

GType   super_files_vfs_file_get_type (void);

#endif /* SUPER_FILES_VFS_FILE_H */
