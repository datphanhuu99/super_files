/*
 *  super-files-file-info.h - Information about a file
 *
 *  Copyright (C) 2003 Novell, Inc.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 *
 */

/* SuperFilesFileInfo is an interface to the SuperFilesFile object.  It
 * provides access to the asynchronous data in the SuperFilesFile.
 * Extensions are passed objects of this type for operations. */

#ifndef SUPER_FILES_FILE_INFO_H
#define SUPER_FILES_FILE_INFO_H

#include <glib-object.h>
#include <gio/gio.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_FILE_INFO           (super_files_file_info_get_type ())
#define SUPER_FILES_FILE_INFO(obj)           (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_FILE_INFO, SuperFilesFileInfo))
#define SUPER_FILES_IS_FILE_INFO(obj)        (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_FILE_INFO))
#define SUPER_FILES_FILE_INFO_GET_IFACE(obj) (G_TYPE_INSTANCE_GET_INTERFACE ((obj), SUPER_FILES_TYPE_FILE_INFO, SuperFilesFileInfoInterface))

#ifndef SUPER_FILES_FILE_DEFINED
#define SUPER_FILES_FILE_DEFINED
/* Using SuperFilesFile for the vtable to make implementing this in
 * SuperFilesFile easier */
typedef struct SuperFilesFile          SuperFilesFile;
#endif

typedef SuperFilesFile SuperFilesFileInfo;
typedef struct _SuperFilesFileInfoInterface SuperFilesFileInfoInterface;

struct _SuperFilesFileInfoInterface
{
	GTypeInterface g_iface;

	gboolean          (*is_gone)              (SuperFilesFileInfo *file);
	
	char *            (*get_name)             (SuperFilesFileInfo *file);
	char *            (*get_uri)              (SuperFilesFileInfo *file);
	char *            (*get_parent_uri)       (SuperFilesFileInfo *file);
	char *            (*get_uri_scheme)       (SuperFilesFileInfo *file);
	
	char *            (*get_mime_type)        (SuperFilesFileInfo *file);
	gboolean          (*is_mime_type)         (SuperFilesFileInfo *file,
						   const char       *mime_Type);
	gboolean          (*is_directory)         (SuperFilesFileInfo *file);
	
	void              (*add_emblem)           (SuperFilesFileInfo *file,
						   const char       *emblem_name);
	char *            (*get_string_attribute) (SuperFilesFileInfo *file,
						   const char       *attribute_name);
	void              (*add_string_attribute) (SuperFilesFileInfo *file,
						   const char       *attribute_name,
						   const char       *value);
	void              (*invalidate_extension_info) (SuperFilesFileInfo *file);
	
	char *            (*get_activation_uri)   (SuperFilesFileInfo *file);

	GFileType         (*get_file_type)        (SuperFilesFileInfo *file);
	GFile *           (*get_location)         (SuperFilesFileInfo *file);
	GFile *           (*get_parent_location)  (SuperFilesFileInfo *file);
	SuperFilesFileInfo* (*get_parent_info)      (SuperFilesFileInfo *file);
	GMount *          (*get_mount)            (SuperFilesFileInfo *file);
	gboolean          (*can_write)            (SuperFilesFileInfo *file);
  
};

GList            *super_files_file_info_list_copy            (GList            *files);
void              super_files_file_info_list_free            (GList            *files);
GType             super_files_file_info_get_type             (void);

/* Return true if the file has been deleted */
gboolean          super_files_file_info_is_gone              (SuperFilesFileInfo *file);

/* Name and Location */
GFileType         super_files_file_info_get_file_type        (SuperFilesFileInfo *file);
GFile *           super_files_file_info_get_location         (SuperFilesFileInfo *file);
char *            super_files_file_info_get_name             (SuperFilesFileInfo *file);
char *            super_files_file_info_get_uri              (SuperFilesFileInfo *file);
char *            super_files_file_info_get_activation_uri   (SuperFilesFileInfo *file);
GFile *           super_files_file_info_get_parent_location  (SuperFilesFileInfo *file);
char *            super_files_file_info_get_parent_uri       (SuperFilesFileInfo *file);
GMount *          super_files_file_info_get_mount            (SuperFilesFileInfo *file);
char *            super_files_file_info_get_uri_scheme       (SuperFilesFileInfo *file);
/* It's not safe to call this recursively multiple times, as it works
 * only for files already cached by Super Files.
 */
SuperFilesFileInfo* super_files_file_info_get_parent_info      (SuperFilesFileInfo *file);

/* File Type */
char *            super_files_file_info_get_mime_type        (SuperFilesFileInfo *file);
gboolean          super_files_file_info_is_mime_type         (SuperFilesFileInfo *file,
							   const char       *mime_type);
gboolean          super_files_file_info_is_directory         (SuperFilesFileInfo *file);
gboolean          super_files_file_info_can_write            (SuperFilesFileInfo *file);


/* Modifying the SuperFilesFileInfo */
void              super_files_file_info_add_emblem           (SuperFilesFileInfo *file,
							   const char       *emblem_name);
char *            super_files_file_info_get_string_attribute (SuperFilesFileInfo *file,
							   const char       *attribute_name);
void              super_files_file_info_add_string_attribute (SuperFilesFileInfo *file,
							   const char       *attribute_name,
							   const char       *value);

/* Invalidating file info */
void              super_files_file_info_invalidate_extension_info (SuperFilesFileInfo *file);

SuperFilesFileInfo *super_files_file_info_lookup                (GFile *location);
SuperFilesFileInfo *super_files_file_info_create                (GFile *location);
SuperFilesFileInfo *super_files_file_info_lookup_for_uri        (const char *uri);
SuperFilesFileInfo *super_files_file_info_create_for_uri        (const char *uri);

G_END_DECLS

#endif
