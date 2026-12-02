/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-search-directory-file.h: Subclass of SuperFilesFile to implement the
   the case of the search directory
 
   Copyright (C) 2003 Red Hat, Inc.
  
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
  
   Author: Alexander Larsson <alexl@redhat.com>
*/

#ifndef SUPER_FILES_SEARCH_DIRECTORY_FILE_H
#define SUPER_FILES_SEARCH_DIRECTORY_FILE_H

#include <libsuper-files-private/super-files-file.h>

#define SUPER_FILES_TYPE_SEARCH_DIRECTORY_FILE super_files_search_directory_file_get_type()
#define SUPER_FILES_SEARCH_DIRECTORY_FILE(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_SEARCH_DIRECTORY_FILE, SuperFilesSearchDirectoryFile))
#define SUPER_FILES_SEARCH_DIRECTORY_FILE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_SEARCH_DIRECTORY_FILE, SuperFilesSearchDirectoryFileClass))
#define SUPER_FILES_IS_SEARCH_DIRECTORY_FILE(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_SEARCH_DIRECTORY_FILE))
#define SUPER_FILES_IS_SEARCH_DIRECTORY_FILE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_SEARCH_DIRECTORY_FILE))
#define SUPER_FILES_SEARCH_DIRECTORY_FILE_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_SEARCH_DIRECTORY_FILE, SuperFilesSearchDirectoryFileClass))

typedef struct SuperFilesSearchDirectoryFileDetails SuperFilesSearchDirectoryFileDetails;

typedef struct {
	SuperFilesFile parent_slot;
	SuperFilesSearchDirectoryFileDetails *details;
} SuperFilesSearchDirectoryFile;

typedef struct {
	SuperFilesFileClass parent_slot;
} SuperFilesSearchDirectoryFileClass;

GType   super_files_search_directory_file_get_type (void);
void    super_files_search_directory_file_update_display_name (SuperFilesSearchDirectoryFile *search_file);

#endif /* SUPER_FILES_SEARCH_DIRECTORY_FILE_H */
