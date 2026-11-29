/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-search-directory.h: Subclass of SuperFilesDirectory to implement
   a virtual directory consisting of the search directory and the search
   icons
 
   Copyright (C) 2005 Novell, Inc
  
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
*/

#ifndef SUPER_FILES_SEARCH_DIRECTORY_H
#define SUPER_FILES_SEARCH_DIRECTORY_H

#include <libsuper-files-private/super-files-directory.h>
#include <libsuper-files-private/super-files-query.h>

#define SUPER_FILES_TYPE_SEARCH_DIRECTORY super_files_search_directory_get_type()
#define SUPER_FILES_SEARCH_DIRECTORY(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_SEARCH_DIRECTORY, SuperFilesSearchDirectory))
#define SUPER_FILES_SEARCH_DIRECTORY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_SEARCH_DIRECTORY, SuperFilesSearchDirectoryClass))
#define SUPER_FILES_IS_SEARCH_DIRECTORY(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_SEARCH_DIRECTORY))
#define SUPER_FILES_IS_SEARCH_DIRECTORY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_SEARCH_DIRECTORY))
#define SUPER_FILES_SEARCH_DIRECTORY_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_SEARCH_DIRECTORY, SuperFilesSearchDirectoryClass))

typedef struct SuperFilesSearchDirectoryDetails SuperFilesSearchDirectoryDetails;

typedef struct {
	SuperFilesDirectory parent_slot;
	SuperFilesSearchDirectoryDetails *details;
} SuperFilesSearchDirectory;

typedef struct {
	SuperFilesDirectoryClass parent_slot;
} SuperFilesSearchDirectoryClass;

GType   super_files_search_directory_get_type             (void);

char   *super_files_search_directory_generate_new_uri     (void);

SuperFilesSearchDirectory *super_files_search_directory_new_from_saved_search (const char *uri);

gboolean       super_files_search_directory_is_saved_search (SuperFilesSearchDirectory *search);
gboolean       super_files_search_directory_is_modified     (SuperFilesSearchDirectory *search);
void           super_files_search_directory_save_search     (SuperFilesSearchDirectory *search);
void           super_files_search_directory_save_to_file    (SuperFilesSearchDirectory *search,
							  const char              *save_file_uri);

SuperFilesQuery *super_files_search_directory_get_query       (SuperFilesSearchDirectory *search);
void           super_files_search_directory_set_query       (SuperFilesSearchDirectory *search,
							  SuperFilesQuery           *query);

#endif /* SUPER_FILES_SEARCH_DIRECTORY_H */
