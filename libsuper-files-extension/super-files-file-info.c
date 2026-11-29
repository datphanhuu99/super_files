/*
 *  super-files-file-info.c - Information about a file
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

#include <config.h>
#include "super-files-file-info.h"
#include "super-files-extension-private.h"

G_DEFINE_INTERFACE (SuperFilesFileInfo, super_files_file_info, G_TYPE_OBJECT)

SuperFilesFileInfo *(*super_files_file_info_getter) (GFile *location, gboolean create);

/**
 * SECTION:super-files-file-info
 * @Title: SuperFilesFileInfo
 * @Short_description: A wrapper interface for extensions to access SuperFilesFile info.
 *
 * This inteface is implemented by SuperFilesFile and provides access to certain information
 * regarding a given file object.  It is also used to add file attributes and notify
 * a file of changes to those attribues when using a #SuperFilesInfoProvider.
 **/

static void
super_files_file_info_default_init (SuperFilesFileInfoInterface *klass)
{
}

/**
 * super_files_file_info_list_copy:
 * @files: (element-type SuperFilesFileInfo): the files to copy
 *
 * Returns: (element-type SuperFilesFileInfo) (transfer full): a copy of @files.
 *  Use #super_files_file_info_list_free to free the list and unref its contents.
 */
GList *
super_files_file_info_list_copy (GList *files)
{
    GList *ret;
    GList *l;
    
    ret = g_list_copy (files);
    for (l = ret; l != NULL; l = l->next) {
        g_object_ref (G_OBJECT (l->data));
    }

    return ret;
}

/**
 * super_files_file_info_list_free:
 * @files: (element-type SuperFilesFileInfo): a list created with
 *   #super_files_file_info_list_copy
 *
 */
void              
super_files_file_info_list_free (GList *files)
{
    GList *l;
    
    for (l = files; l != NULL; l = l->next) {
        g_object_unref (G_OBJECT (l->data));
    }
    
    g_list_free (files);
}

gboolean
super_files_file_info_is_gone (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), FALSE);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->is_gone != NULL, FALSE);
	
	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->is_gone (file);
}

GFileType
super_files_file_info_get_file_type (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), G_FILE_TYPE_UNKNOWN);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_file_type != NULL, G_FILE_TYPE_UNKNOWN);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_file_type (file);
}

char *
super_files_file_info_get_name (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_name != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_name (file);
}

/**
 * super_files_file_info_get_location:
 * @file: a #SuperFilesFileInfo
 *
 * Returns: (transfer full): a #GFile for the location of @file
 */
GFile *
super_files_file_info_get_location (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_location != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_location (file);
}
char *
super_files_file_info_get_uri (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_uri != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_uri (file);
}

char *
super_files_file_info_get_activation_uri (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_activation_uri != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_activation_uri (file);
}

/**
 * super_files_file_info_get_parent_location:
 * @file: a #SuperFilesFileInfo
 *
 * Returns: (allow-none) (transfer full): a #GFile for the parent location of @file, 
 *   or %NULL if @file has no parent
 */
GFile *
super_files_file_info_get_parent_location (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_parent_location != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_parent_location (file);
}

char *
super_files_file_info_get_parent_uri (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_parent_uri != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_parent_uri (file);
}

/**
 * super_files_file_info_get_parent_info:
 * @file: a #SuperFilesFileInfo
 *
 * Returns: (allow-none) (transfer full): a #SuperFilesFileInfo for the parent of @file,
 *   or %NULL if @file has no parent
 */
SuperFilesFileInfo *
super_files_file_info_get_parent_info (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_parent_info != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_parent_info (file);
}

/**
 * super_files_file_info_get_mount:
 * @file: a #SuperFilesFileInfo
 *
 * Returns: (allow-none) (transfer full): a #GMount for the mount of @file, 
 *   or %NULL if @file has no mount
 */
GMount *
super_files_file_info_get_mount (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_mount != NULL, NULL);
    
	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_mount (file);
}

char *
super_files_file_info_get_uri_scheme (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_uri_scheme != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_uri_scheme (file);
}

char *
super_files_file_info_get_mime_type (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_mime_type != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_mime_type (file);
}

gboolean
super_files_file_info_is_mime_type (SuperFilesFileInfo *file,
				 const char *mime_type)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), FALSE);
	g_return_val_if_fail (mime_type != NULL, FALSE);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->is_mime_type != NULL, FALSE);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->is_mime_type (file,
								  mime_type);
}

gboolean
super_files_file_info_is_directory (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), FALSE);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->is_directory != NULL, FALSE);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->is_directory (file);
}

gboolean
super_files_file_info_can_write (SuperFilesFileInfo *file)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), FALSE);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->can_write != NULL, FALSE);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->can_write (file);
}

void
super_files_file_info_add_emblem (SuperFilesFileInfo *file,
			       const char *emblem_name)
{
	g_return_if_fail (SUPER_FILES_IS_FILE_INFO (file));
	g_return_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->add_emblem != NULL);

	SUPER_FILES_FILE_INFO_GET_IFACE (file)->add_emblem (file, emblem_name);
}

char *
super_files_file_info_get_string_attribute (SuperFilesFileInfo *file,
					 const char *attribute_name)
{
	g_return_val_if_fail (SUPER_FILES_IS_FILE_INFO (file), NULL);
	g_return_val_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_string_attribute != NULL, NULL);
	g_return_val_if_fail (attribute_name != NULL, NULL);

	return SUPER_FILES_FILE_INFO_GET_IFACE (file)->get_string_attribute
		(file, attribute_name);
}

void
super_files_file_info_add_string_attribute (SuperFilesFileInfo *file,
					 const char *attribute_name,
					 const char *value)
{
	g_return_if_fail (SUPER_FILES_IS_FILE_INFO (file));
	g_return_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->add_string_attribute != NULL);
	g_return_if_fail (attribute_name != NULL);
	g_return_if_fail (value != NULL);
	
	SUPER_FILES_FILE_INFO_GET_IFACE (file)->add_string_attribute
		(file, attribute_name, value);
}

/**
 * super_files_file_info_invalidate_extension_info:
 * @file: a #SuperFilesFile
 *
 * Notifies super-files to re-run info provider extensions on the given file.
 *
 * This is useful if you have an extension that listens or responds to some external
 * interface for changes to local file metadata (such as a cloud drive changing file emblems.)
 *
 * When a change such as this occurs, call this on the file in question, and super-files will
 * schedule a call to extension->update_file_info to update its own internal metadata.
 *
 * NOTE: This does *not* need to be called on the tail end of a update_full/update_complete
 * asynchronous extension.  Prior to Super Files 3.6 this was indeed the case, however, due to a
 * recursion issue in super-files-directory-async.c (see super-files 9e67417f8f09.)
 */
void
super_files_file_info_invalidate_extension_info (SuperFilesFileInfo *file)
{
	g_return_if_fail (SUPER_FILES_IS_FILE_INFO (file));
	g_return_if_fail (SUPER_FILES_FILE_INFO_GET_IFACE (file)->invalidate_extension_info != NULL);
	
	SUPER_FILES_FILE_INFO_GET_IFACE (file)->invalidate_extension_info (file);
}

/**
 * super_files_file_info_lookup:
 * @location: the location to lookup the file info for
 *
 * Returns: (transfer full): a #SuperFilesFileInfo
 */
SuperFilesFileInfo *
super_files_file_info_lookup (GFile *location)
{
	return super_files_file_info_getter (location, FALSE);
}

/**
 * super_files_file_info_create:
 * @location: the location to create the file info for
 *
 * Returns: (transfer full): a #SuperFilesFileInfo
 */
SuperFilesFileInfo *
super_files_file_info_create (GFile *location)
{
	return super_files_file_info_getter (location, TRUE);
}

/**
 * super_files_file_info_lookup_for_uri:
 * @uri: the URI to lookup the file info for
 *
 * Returns: (transfer full): a #SuperFilesFileInfo
 */
SuperFilesFileInfo *
super_files_file_info_lookup_for_uri (const char *uri)
{
	GFile *location;
	SuperFilesFile *file;

	location = g_file_new_for_uri (uri);
	file = super_files_file_info_lookup (location);
	g_object_unref (location);

	return file;
}

/**
 * super_files_file_info_create_for_uri:
 * @uri: the URI to lookup the file info for
 *
 * Returns: (transfer full): a #SuperFilesFileInfo
 */
SuperFilesFileInfo *
super_files_file_info_create_for_uri (const char *uri)
{
	GFile *location;
	SuperFilesFile *file;

	location = g_file_new_for_uri (uri);
	file = super_files_file_info_create (location);
	g_object_unref (location);

	return file;
}
