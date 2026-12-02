/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-merged-directory.h: Subclass of SuperFilesDirectory to implement
   a virtual directory consisting of the merged contents of some real
   directories.
 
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

#ifndef SUPER_FILES_MERGED_DIRECTORY_H
#define SUPER_FILES_MERGED_DIRECTORY_H

#include <libsuper-files-private/super-files-directory.h>

#define SUPER_FILES_TYPE_MERGED_DIRECTORY super_files_merged_directory_get_type()
#define SUPER_FILES_MERGED_DIRECTORY(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_MERGED_DIRECTORY, SuperFilesMergedDirectory))
#define SUPER_FILES_MERGED_DIRECTORY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_MERGED_DIRECTORY, SuperFilesMergedDirectoryClass))
#define SUPER_FILES_IS_MERGED_DIRECTORY(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_MERGED_DIRECTORY))
#define SUPER_FILES_IS_MERGED_DIRECTORY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_MERGED_DIRECTORY))
#define SUPER_FILES_MERGED_DIRECTORY_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_MERGED_DIRECTORY, SuperFilesMergedDirectoryClass))

typedef struct SuperFilesMergedDirectoryDetails SuperFilesMergedDirectoryDetails;

typedef struct {
	SuperFilesDirectory parent_slot;
	SuperFilesMergedDirectoryDetails *details;
} SuperFilesMergedDirectory;

typedef struct {
	SuperFilesDirectoryClass parent_slot;

	void (* add_real_directory)    (SuperFilesMergedDirectory *merged_directory,
					SuperFilesDirectory       *real_directory);
	void (* remove_real_directory) (SuperFilesMergedDirectory *merged_directory,
					SuperFilesDirectory       *real_directory);
} SuperFilesMergedDirectoryClass;

GType   super_files_merged_directory_get_type              (void);
void    super_files_merged_directory_add_real_directory    (SuperFilesMergedDirectory *merged_directory,
							 SuperFilesDirectory       *real_directory);
void    super_files_merged_directory_remove_real_directory (SuperFilesMergedDirectory *merged_directory,
							 SuperFilesDirectory       *real_directory);
GList * super_files_merged_directory_get_real_directories  (SuperFilesMergedDirectory *merged_directory);

#endif /* SUPER_FILES_MERGED_DIRECTORY_H */
