/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-file.h: Super Files file model.
 
   Copyright (C) 1999, 2000, 2001 Eazel, Inc.
  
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

#ifndef SUPER_FILES_FILE_H
#define SUPER_FILES_FILE_H

#include <gtk/gtk.h>
#include <gio/gio.h>
#include <pango/pango.h>
#include <libsuper-files-private/super-files-file-attributes.h>
#include <libsuper-files-private/super-files-icon-info.h>
#include <libsuper-files-private/super-files-search-engine.h>

/* SuperFilesFile is an object used to represent a single element of a
 * SuperFilesDirectory. It's lightweight and relies on SuperFilesDirectory
 * to do most of the work.
 */

/* SuperFilesFile is defined both here and in super-files-directory.h. */
#ifndef SUPER_FILES_FILE_DEFINED
#define SUPER_FILES_FILE_DEFINED
typedef struct SuperFilesFile SuperFilesFile;
#endif

#define SUPER_FILES_TYPE_FILE super_files_file_get_type()
#define SUPER_FILES_FILE(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_FILE, SuperFilesFile))
#define SUPER_FILES_FILE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_FILE, SuperFilesFileClass))
#define SUPER_FILES_IS_FILE(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_FILE))
#define SUPER_FILES_IS_FILE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_FILE))
#define SUPER_FILES_FILE_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_FILE, SuperFilesFileClass))

typedef enum {
	SUPER_FILES_FILE_SORT_NONE,
	SUPER_FILES_FILE_SORT_BY_DISPLAY_NAME,
	SUPER_FILES_FILE_SORT_BY_SIZE,
	SUPER_FILES_FILE_SORT_BY_TYPE,
    SUPER_FILES_FILE_SORT_BY_DETAILED_TYPE,
	SUPER_FILES_FILE_SORT_BY_MTIME,
    SUPER_FILES_FILE_SORT_BY_ATIME,
	SUPER_FILES_FILE_SORT_BY_TRASHED_TIME,
	SUPER_FILES_FILE_SORT_BY_BTIME,
	SUPER_FILES_FILE_SORT_BY_SEARCH_RESULT_COUNT,
	SUPER_FILES_FILE_SORT_BY_EXTENSION
} SuperFilesFileSortType;
typedef enum {
	SUPER_FILES_REQUEST_NOT_STARTED,
	SUPER_FILES_REQUEST_IN_PROGRESS,
	SUPER_FILES_REQUEST_DONE
} SuperFilesRequestStatus;

typedef enum {
	SUPER_FILES_FILE_ICON_FLAGS_NONE = 0,
	SUPER_FILES_FILE_ICON_FLAGS_USE_THUMBNAILS = (1<<0),
	SUPER_FILES_FILE_ICON_FLAGS_IGNORE_VISITING = (1<<1),
	SUPER_FILES_FILE_ICON_FLAGS_EMBEDDING_TEXT = (1<<2),
	SUPER_FILES_FILE_ICON_FLAGS_FOR_DRAG_ACCEPT = (1<<3),
	SUPER_FILES_FILE_ICON_FLAGS_FOR_OPEN_FOLDER = (1<<4),
	/* whether the thumbnail size must match the display icon size */
	SUPER_FILES_FILE_ICON_FLAGS_FORCE_THUMBNAIL_SIZE = (1<<5),
	/* uses the icon of the mount if present */
	SUPER_FILES_FILE_ICON_FLAGS_USE_MOUNT_ICON = (1<<6),
	/* render the mount icon as an emblem over the regular one */
	SUPER_FILES_FILE_ICON_FLAGS_USE_MOUNT_ICON_AS_EMBLEM = (1<<7),
    SUPER_FILES_FILE_ICON_FLAGS_PIN_HEIGHT_FOR_DESKTOP = (1<<8)
} SuperFilesFileIconFlags;

typedef enum {
    SUPER_FILES_DATE_TYPE_MODIFIED,
    SUPER_FILES_DATE_TYPE_CHANGED,
    SUPER_FILES_DATE_TYPE_ACCESSED,
    SUPER_FILES_DATE_TYPE_PERMISSIONS_CHANGED,
    SUPER_FILES_DATE_TYPE_TRASHED,
    SUPER_FILES_DATE_TYPE_CREATED
} SuperFilesDateType;

typedef enum {
    SUPER_FILES_FILE_TOOLTIP_FLAGS_NONE = 0,
    SUPER_FILES_FILE_TOOLTIP_FLAGS_FILE_TYPE =  (1<<0),
    SUPER_FILES_FILE_TOOLTIP_FLAGS_MOD_DATE = (1<<1),
    SUPER_FILES_FILE_TOOLTIP_FLAGS_ACCESS_DATE = (1<<2),
    SUPER_FILES_FILE_TOOLTIP_FLAGS_PATH = (1<<3),
    SUPER_FILES_FILE_TOOLTIP_FLAGS_CREATED_DATE = (1<<4)
} SuperFilesFileTooltipFlags;

typedef enum {
    SUPER_FILES_FILE_LOAD_DEFERRED_ATTRS_NO,
    SUPER_FILES_FILE_LOAD_DEFERRED_ATTRS_YES,
    SUPER_FILES_FILE_LOAD_DEFERRED_ATTRS_PRELOAD
} SuperFilesFileLoadDeferredAttrs;

/* Emblems sometimes displayed for SuperFilesFiles. Do not localize. */
#define SUPER_FILES_FILE_EMBLEM_NAME_SYMBOLIC_LINK "symbolic-link"
#define SUPER_FILES_FILE_EMBLEM_NAME_CANT_READ "unreadable"
#define SUPER_FILES_FILE_EMBLEM_NAME_CANT_WRITE "readonly"
#define SUPER_FILES_FILE_EMBLEM_NAME_TRASH "trash"
#define SUPER_FILES_FILE_EMBLEM_NAME_NOTE "note"
#define SUPER_FILES_FILE_EMBLEM_NAME_FAVORITE "xapp-favorite"

typedef void (*SuperFilesFileCallback)          (SuperFilesFile  *file,
				               gpointer       callback_data);
typedef void (*SuperFilesFileListCallback)      (GList         *file_list,
				               gpointer       callback_data);
typedef void (*SuperFilesFileOperationCallback) (SuperFilesFile  *file,
					       GFile         *result_location,
					       GError        *error,
					       gpointer       callback_data);
typedef int (*SuperFilesWidthMeasureCallback)   (const char    *string,
					       void	     *context);
typedef char * (*SuperFilesTruncateCallback)    (const char    *string,
					       int	      width,
					       void	     *context);

#define SUPER_FILES_FILE_ATTRIBUTES_FOR_ICON (SUPER_FILES_FILE_ATTRIBUTE_INFO | SUPER_FILES_FILE_ATTRIBUTE_LINK_INFO | SUPER_FILES_FILE_ATTRIBUTE_THUMBNAIL)
#define SUPER_FILES_FILE_DEFERRED_ATTRIBUTES (SUPER_FILES_FILE_ATTRIBUTE_THUMBNAIL | SUPER_FILES_FILE_ATTRIBUTE_EXTENSION_INFO)

typedef void SuperFilesFileListHandle;

/* GObject requirements. */
GType                   super_files_file_get_type                          (void);

/* Getting at a single file. */
SuperFilesFile *          super_files_file_get                               (GFile                          *location);
SuperFilesFile *          super_files_file_get_by_uri                        (const char                     *uri);

/* Get a file only if the super-files version already exists */
SuperFilesFile *          super_files_file_get_existing                      (GFile                          *location);
SuperFilesFile *          super_files_file_get_existing_by_uri               (const char                     *uri);

/* Covers for g_object_ref and g_object_unref that provide two conveniences:
 * 1) Using these is type safe.
 * 2) You are allowed to call these with NULL,
 */
SuperFilesFile *          super_files_file_ref                               (SuperFilesFile                   *file);
void                    super_files_file_unref                             (SuperFilesFile                   *file);

/* Monitor the file. */
void                    super_files_file_monitor_add                       (SuperFilesFile                   *file,
									 gconstpointer                   client,
									 SuperFilesFileAttributes          attributes);
void                    super_files_file_monitor_remove                    (SuperFilesFile                   *file,
									 gconstpointer                   client);

/* Waiting for data that's read asynchronously.
 * This interface currently works only for metadata, but could be expanded
 * to other attributes as well.
 */
void                    super_files_file_call_when_ready                   (SuperFilesFile                   *file,
									 SuperFilesFileAttributes          attributes,
									 SuperFilesFileCallback            callback,
									 gpointer                        callback_data);
void                    super_files_file_cancel_call_when_ready            (SuperFilesFile                   *file,
									 SuperFilesFileCallback            callback,
									 gpointer                        callback_data);
gboolean                super_files_file_check_if_ready                    (SuperFilesFile                   *file,
									 SuperFilesFileAttributes          attributes);
void                    super_files_file_invalidate_attributes             (SuperFilesFile                   *file,
									 SuperFilesFileAttributes          attributes);
void                    super_files_file_invalidate_all_attributes         (SuperFilesFile                   *file);

void                    super_files_file_increment_thumbnail_try_count     (SuperFilesFile                   *file);

/* Basic attributes for file objects. */
gboolean                super_files_file_contains_text                     (SuperFilesFile                   *file);
char *                  super_files_file_get_display_name                  (SuperFilesFile                   *file);
char *                  super_files_file_get_edit_name                     (SuperFilesFile                   *file);
char *                  super_files_file_get_name                          (SuperFilesFile                   *file);
const char *            super_files_file_peek_name                         (SuperFilesFile                   *file);

GFile *                 super_files_file_get_location                      (SuperFilesFile                   *file);
char *			 super_files_file_get_description			 (SuperFilesFile			 *file);
char *                  super_files_file_get_uri                           (SuperFilesFile                   *file);
char *                  super_files_file_get_local_uri                     (SuperFilesFile                   *file);
char *                  super_files_file_get_path                          (SuperFilesFile                   *file);
char *                  super_files_file_get_uri_scheme                    (SuperFilesFile                   *file);
gboolean                super_files_file_has_uri_scheme                    (SuperFilesFile *file, const gchar *scheme);
SuperFilesFile *          super_files_file_get_parent                        (SuperFilesFile                   *file);
GFile *                 super_files_file_get_parent_location               (SuperFilesFile                   *file);
char *                  super_files_file_get_parent_uri                    (SuperFilesFile                   *file);
char *                  super_files_file_get_parent_uri_for_display        (SuperFilesFile                   *file);
gboolean                super_files_file_can_get_size                      (SuperFilesFile                   *file);
goffset                 super_files_file_get_size                          (SuperFilesFile                   *file);
time_t                  super_files_file_get_mtime                         (SuperFilesFile                   *file);
time_t                  super_files_file_get_ctime                         (SuperFilesFile                   *file);
GFileType               super_files_file_get_file_type                     (SuperFilesFile                   *file);
char *                  super_files_file_get_mime_type                     (SuperFilesFile                   *file);
gboolean                super_files_file_is_mime_type                      (SuperFilesFile                   *file,
									 const char                     *mime_type);
gboolean                super_files_file_is_launchable                     (SuperFilesFile                   *file);
gboolean                super_files_file_is_symbolic_link                  (SuperFilesFile                   *file);
gboolean                super_files_file_is_mountpoint                     (SuperFilesFile                   *file);
GMount *                super_files_file_get_mount                         (SuperFilesFile                   *file);
void                    super_files_file_set_mount                         (SuperFilesFile                   *file,
                                                                     GMount                     *mount);
void                    super_files_file_refresh_volume_space              (SuperFilesFile                   *file,
                                                                     gboolean                    force);
char *                  super_files_file_get_volume_free_space             (SuperFilesFile                   *file);
gint                    super_files_file_get_volume_disk_full_percent      (SuperFilesFile                   *file);
char *                  super_files_file_get_volume_name                   (SuperFilesFile                   *file);
char *                  super_files_file_get_symbolic_link_target_path     (SuperFilesFile                   *file);
char *                  super_files_file_get_symbolic_link_target_uri      (SuperFilesFile                   *file);
gboolean                super_files_file_is_broken_symbolic_link           (SuperFilesFile                   *file);
gboolean                super_files_file_is_super_files_link                  (SuperFilesFile                   *file);
gboolean                super_files_file_is_executable                     (SuperFilesFile                   *file);
gboolean                super_files_file_is_directory                      (SuperFilesFile                   *file);
gboolean                super_files_file_is_user_special_directory         (SuperFilesFile                   *file,
									 GUserDirectory                 special_directory);
gboolean		super_files_file_is_archive			(SuperFilesFile			*file);
gboolean                super_files_file_is_in_trash                       (SuperFilesFile                   *file);
gboolean                super_files_file_is_in_recent                      (SuperFilesFile                   *file);
gboolean                super_files_file_is_in_favorites                   (SuperFilesFile                   *file);
gboolean                super_files_file_is_in_search                      (SuperFilesFile                   *file);
gboolean                super_files_file_is_unavailable_favorite           (SuperFilesFile                   *file);
gboolean                super_files_file_is_in_admin                       (SuperFilesFile                   *file);
gboolean                super_files_file_is_in_desktop                     (SuperFilesFile                   *file);
gboolean		super_files_file_is_home				(SuperFilesFile                   *file);
gboolean                super_files_file_is_desktop_directory              (SuperFilesFile                   *file);
GError *                super_files_file_get_file_info_error               (SuperFilesFile                   *file);
gboolean                super_files_file_get_directory_item_count          (SuperFilesFile                   *file,
									 guint                          *count,
									 gboolean                       *count_unreadable);
void                    super_files_file_recompute_deep_counts             (SuperFilesFile                   *file);
SuperFilesRequestStatus   super_files_file_get_deep_counts                   (SuperFilesFile                   *file,
									 guint                          *directory_count,
									 guint                          *file_count,
									 guint                          *unreadable_directory_count,
                                     guint                          *hidden_count,
									 goffset                         *total_size,
									 gboolean                        force);
gboolean                super_files_file_should_show_thumbnail             (SuperFilesFile                   *file);
void                    super_files_file_delete_thumbnail                  (SuperFilesFile                   *file);
gboolean                super_files_file_has_loaded_thumbnail              (SuperFilesFile                   *file);
char *                  super_files_file_get_thumbnail_path                (SuperFilesFile                   *file);
gboolean                super_files_file_should_show_directory_item_count  (SuperFilesFile                   *file);
gboolean                super_files_file_should_show_type                  (SuperFilesFile                   *file);
GList *                 super_files_file_get_keywords                      (SuperFilesFile                   *file);
GList *                 super_files_file_get_emblem_icons                  (SuperFilesFile                   *file,
                                                                     SuperFilesFile                   *view_file);
gboolean                super_files_file_get_directory_item_mime_types     (SuperFilesFile                   *file,
									 GList                         **mime_list);

void                    super_files_file_set_attributes                    (SuperFilesFile                   *file,
									 GFileInfo                      *attributes,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
GFilesystemPreviewType  super_files_file_get_filesystem_use_preview        (SuperFilesFile *file);

char *                  super_files_file_get_filesystem_id                 (SuperFilesFile                   *file);

SuperFilesFile *          super_files_file_get_trash_original_file           (SuperFilesFile                   *file);

/* Permissions. */
gboolean                super_files_file_can_get_permissions               (SuperFilesFile                   *file);
gboolean                super_files_file_can_set_permissions               (SuperFilesFile                   *file);
guint                   super_files_file_get_permissions                   (SuperFilesFile                   *file);
gboolean                super_files_file_can_get_owner                     (SuperFilesFile                   *file);
gboolean                super_files_file_can_set_owner                     (SuperFilesFile                   *file);
gboolean                super_files_file_can_get_group                     (SuperFilesFile                   *file);
gboolean                super_files_file_can_set_group                     (SuperFilesFile                   *file);
char *                  super_files_file_get_owner_name                    (SuperFilesFile                   *file);
char *                  super_files_file_get_group_name                    (SuperFilesFile                   *file);
GList *                 super_files_get_user_names                         (void);
GList *                 super_files_get_all_group_names                    (void);
GList *                 super_files_file_get_settable_group_names          (SuperFilesFile                   *file);
gboolean                super_files_file_can_get_selinux_context           (SuperFilesFile                   *file);
char *                  super_files_file_get_selinux_context               (SuperFilesFile                   *file);

/* "Capabilities". */
gboolean                super_files_file_can_read                          (SuperFilesFile                   *file);
gboolean                super_files_file_can_write                         (SuperFilesFile                   *file);
gboolean                super_files_file_can_execute                       (SuperFilesFile                   *file);
gboolean                super_files_file_can_rename                        (SuperFilesFile                   *file);
gboolean                super_files_file_can_delete                        (SuperFilesFile                   *file);
gboolean                super_files_file_can_trash                         (SuperFilesFile                   *file);

gboolean                super_files_file_can_mount                         (SuperFilesFile                   *file);
gboolean                super_files_file_can_unmount                       (SuperFilesFile                   *file);
gboolean                super_files_file_can_eject                         (SuperFilesFile                   *file);
gboolean                super_files_file_can_start                         (SuperFilesFile                   *file);
gboolean                super_files_file_can_start_degraded                (SuperFilesFile                   *file);
gboolean                super_files_file_can_stop                          (SuperFilesFile                   *file);
GDriveStartStopType     super_files_file_get_start_stop_type               (SuperFilesFile                   *file);
gboolean                super_files_file_can_poll_for_media                (SuperFilesFile                   *file);
gboolean                super_files_file_is_media_check_automatic          (SuperFilesFile                   *file);

void                    super_files_file_mount                             (SuperFilesFile                   *file,
									 GMountOperation                *mount_op,
									 GCancellable                   *cancellable,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
void                    super_files_file_unmount                           (SuperFilesFile                   *file,
									 GMountOperation                *mount_op,
									 GCancellable                   *cancellable,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
void                    super_files_file_eject                             (SuperFilesFile                   *file,
									 GMountOperation                *mount_op,
									 GCancellable                   *cancellable,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);

void                    super_files_file_start                             (SuperFilesFile                   *file,
									 GMountOperation                *start_op,
									 GCancellable                   *cancellable,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
void                    super_files_file_stop                              (SuperFilesFile                   *file,
									 GMountOperation                *mount_op,
									 GCancellable                   *cancellable,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
void                    super_files_file_poll_for_media                    (SuperFilesFile                   *file);

/* Basic operations for file objects. */
void                    super_files_file_set_owner                         (SuperFilesFile                   *file,
									 const char                     *user_name_or_id,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
void                    super_files_file_set_group                         (SuperFilesFile                   *file,
									 const char                     *group_name_or_id,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
void                    super_files_file_set_permissions                   (SuperFilesFile                   *file,
									 guint32                         permissions,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
void                    super_files_file_rename                            (SuperFilesFile                   *file,
									 const char                     *new_name,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);
void                    super_files_file_cancel                            (SuperFilesFile                   *file,
									 SuperFilesFileOperationCallback   callback,
									 gpointer                        callback_data);

/* Return true if this file has already been deleted.
 * This object will be unref'd after sending the files_removed signal,
 * but it could hang around longer if someone ref'd it.
 */
gboolean                super_files_file_is_gone                           (SuperFilesFile                   *file);

/* Return true if this file is not confirmed to have ever really
 * existed. This is true when the SuperFilesFile object has been created, but no I/O
 * has yet confirmed the existence of a file by that name.
 */
gboolean                super_files_file_is_not_yet_confirmed              (SuperFilesFile                   *file);

/* Simple getting and setting top-level metadata. */
char *                  super_files_file_get_metadata                      (SuperFilesFile                   *file,
									 const char                     *key,
									 const char                     *default_metadata);
GList *                 super_files_file_get_metadata_list                 (SuperFilesFile                   *file,
									 const char                     *key);
void                    super_files_file_set_metadata                      (SuperFilesFile                   *file,
									 const char                     *key,
									 const char                     *default_metadata,
									 const char                     *metadata);
void                    super_files_file_set_metadata_list                 (SuperFilesFile                   *file,
									 const char                     *key,
									 GList                          *list);
void                    super_files_file_set_desktop_grid_adjusts (SuperFilesFile   *file,
                                                            const char *key,
                                                            int         int_a,
                                                            int         int_b);
void                    super_files_file_get_desktop_grid_adjusts (SuperFilesFile   *file,
                                                            const char *key,
                                                            int        *int_a,
                                                            int        *int_b);
/* Covers for common data types. */
gboolean                super_files_file_get_boolean_metadata              (SuperFilesFile                   *file,
									 const char                     *key,
									 gboolean                        default_metadata);
void                    super_files_file_set_boolean_metadata              (SuperFilesFile                   *file,
									 const char                     *key,
									 gboolean                        default_metadata,
									 gboolean                        metadata);
int                     super_files_file_get_integer_metadata              (SuperFilesFile                   *file,
									 const char                     *key,
									 int                             default_metadata);
void                    super_files_file_set_integer_metadata              (SuperFilesFile                   *file,
									 const char                     *key,
									 int                             default_metadata,
									 int                             metadata);

#define UNDEFINED_TIME ((time_t) (-1))

time_t                  super_files_file_get_time_metadata                 (SuperFilesFile                  *file,
									 const char                    *key);
void                    super_files_file_set_time_metadata                 (SuperFilesFile                  *file,
									 const char                    *key,
									 time_t                         time);


/* Attributes for file objects as user-displayable strings. */
char *                  super_files_date_time_to_display_string            (GDateTime                  *date_time);
char *                  super_files_file_get_string_attribute              (SuperFilesFile                   *file,
									 const char                     *attribute_name);
char *                  super_files_file_get_string_attribute_q            (SuperFilesFile                   *file,
									 GQuark                          attribute_q);
char *                  super_files_file_get_string_attribute_with_default (SuperFilesFile                   *file,
									 const char                     *attribute_name);
char *                  super_files_file_get_string_attribute_with_default_q (SuperFilesFile                  *file,
									 GQuark                          attribute_q);

/* Matching with another URI. */
gboolean                super_files_file_matches_uri                       (SuperFilesFile                   *file,
									 const char                     *uri);

/* Is the file local? */
gboolean                super_files_file_is_local                          (SuperFilesFile                   *file);

/* Comparing two file objects for sorting */
SuperFilesFileSortType    super_files_file_get_default_sort_type             (SuperFilesFile                   *file,
									 gboolean                       *reversed);
const gchar *           super_files_file_get_default_sort_attribute        (SuperFilesFile                   *file,
									 gboolean                       *reversed);

int                     super_files_file_compare_for_sort                  (SuperFilesFile                   *file_1,
									 SuperFilesFile                   *file_2,
									 SuperFilesFileSortType            sort_type,
									 gboolean			 directories_first,
									 gboolean            favorites_first,
									 gboolean		  	 reversed,
                                     gpointer                       search_dir);
int                     super_files_file_compare_for_sort_by_attribute     (SuperFilesFile                   *file_1,
									 SuperFilesFile                   *file_2,
									 const char                     *attribute,
									 gboolean                        directories_first,
									 gboolean                        favorites_first,
									 gboolean                        reversed,
                                     gpointer                        search_dir);
int                     super_files_file_compare_for_sort_by_attribute_q   (SuperFilesFile                   *file_1,
									 SuperFilesFile                   *file_2,
									 GQuark                          attribute,
									 gboolean                        directories_first,
									 gboolean                        favorites_first,
									 gboolean                        reversed,
                                     gpointer                        search_dir);
gboolean                super_files_file_is_date_sort_attribute_q          (GQuark                          attribute);
gboolean                super_files_file_attribute_slow_sort               (const gchar                    *sort_attribute);

int                     super_files_file_compare_display_name              (SuperFilesFile                   *file_1,
									 const char                     *pattern);
int                     super_files_file_compare_location                  (SuperFilesFile                    *file_1,
                                                                         SuperFilesFile                    *file_2);

/* filtering functions for use by various directory views */
gboolean                super_files_file_is_hidden_file                    (SuperFilesFile                   *file);
gboolean                super_files_file_should_show                       (SuperFilesFile                   *file,
									 gboolean                        show_hidden,
									 gboolean                        show_foreign);
GList                  *super_files_file_list_filter_hidden                (GList                          *files,
									 gboolean                        show_hidden);


/* Get the URI that's used when activating the file.
 * Getting this can require reading the contents of the file.
 */
gboolean                super_files_file_is_launcher                       (SuperFilesFile                   *file);
gboolean                super_files_file_is_foreign_link                   (SuperFilesFile                   *file);
gboolean                super_files_file_is_trusted_link                   (SuperFilesFile                   *file);
gboolean                super_files_file_has_activation_uri                (SuperFilesFile                   *file);
char *                  super_files_file_get_activation_uri                (SuperFilesFile                   *file);
GFile *                 super_files_file_get_activation_location           (SuperFilesFile                   *file);
char *                  super_files_file_get_activation_path               (SuperFilesFile                   *file);

char *                  super_files_file_get_drop_target_uri               (SuperFilesFile                   *file);

GIcon *                 super_files_file_get_gicon                         (SuperFilesFile                   *file,
                                                                     SuperFilesFileIconFlags           flags);
gchar *                 super_files_file_get_control_icon_name             (SuperFilesFile                   *file);

SuperFilesIconInfo *      super_files_file_get_icon                          (SuperFilesFile                   *file,
									 int                             size,
                                     int                             max_width,
                                     int                             scale,
									 SuperFilesFileIconFlags           flags);
GdkPixbuf *             super_files_file_get_icon_pixbuf                   (SuperFilesFile                   *file,
									 int                             size,
									 gboolean                        force_size,
                                     int                             scale,
									 SuperFilesFileIconFlags           flags);

gboolean                super_files_file_has_open_window                   (SuperFilesFile                   *file);
void                    super_files_file_set_has_open_window               (SuperFilesFile                   *file,
									 gboolean                        has_open_window);

/* Thumbnailing handling */
gboolean                super_files_file_is_thumbnailing                   (SuperFilesFile                   *file);

/* Convenience functions for dealing with a list of SuperFilesFile objects that each have a ref.
 * These are just convenient names for functions that work on lists of GtkObject *.
 */
GList *                 super_files_file_list_ref                          (GList                          *file_list);
void                    super_files_file_list_unref                        (GList                          *file_list);
void                    super_files_file_list_free                         (GList                          *file_list);
GList *                 super_files_file_list_copy                         (GList                          *file_list);
GList *                 super_files_file_list_from_uris                    (GList                          *uri_list);
GList *			super_files_file_list_sort_by_display_name		(GList				*file_list);
void                    super_files_file_list_call_when_ready              (GList                          *file_list,
									 SuperFilesFileAttributes          attributes,
									 SuperFilesFileListHandle        **handle,
									 SuperFilesFileListCallback        callback,
									 gpointer                        callback_data);
void                    super_files_file_list_cancel_call_when_ready       (SuperFilesFileListHandle         *handle);

char *   super_files_file_get_owner_as_string            (SuperFilesFile          *file,
                                                          gboolean           include_real_name);
char *   super_files_file_get_type_as_string             (SuperFilesFile          *file);
char *   super_files_file_get_detailed_type_as_string    (SuperFilesFile          *file);

gchar *  super_files_file_construct_tooltip              (SuperFilesFile *file, SuperFilesFileTooltipFlags flags, gpointer search_dir);

gboolean super_files_file_has_thumbnail_access_problem   (SuperFilesFile *file);

gint     super_files_file_get_monitor_number             (SuperFilesFile *file);
void     super_files_file_set_monitor_number             (SuperFilesFile *file, gint monitor);
void     super_files_file_get_position                   (SuperFilesFile *file, GdkPoint *point);
void     super_files_file_set_position                   (SuperFilesFile *file, gint x, gint y);
gboolean super_files_file_get_is_desktop_orphan          (SuperFilesFile *file);
void     super_files_file_set_is_desktop_orphan          (SuperFilesFile *file, gboolean is_desktop_orphan);

gboolean super_files_file_get_pinning                    (SuperFilesFile *file);
void     super_files_file_set_pinning                    (SuperFilesFile *file, gboolean  pin);
gboolean super_files_file_get_is_favorite                (SuperFilesFile *file);
void     super_files_file_set_is_favorite                (SuperFilesFile *file, gboolean favorite);
void     super_files_file_set_load_deferred_attrs        (SuperFilesFile *file,
                                                   SuperFilesFileLoadDeferredAttrs load_deferred_attrs);
SuperFilesFileLoadDeferredAttrs super_files_file_get_load_deferred_attrs (SuperFilesFile *file);

gboolean super_files_file_add_search_result_data             (SuperFilesFile *file, gpointer search_dir, FileSearchResult *result);
void super_files_file_clear_search_result_data           (SuperFilesFile *file, gpointer search_dir);
gboolean super_files_file_has_search_result              (SuperFilesFile *file, gpointer search_dir);
gint super_files_file_get_search_result_count            (SuperFilesFile *file, gpointer search_dir);
gchar *super_files_file_get_search_result_count_as_string (SuperFilesFile *file, gpointer search_dir);
gchar *super_files_file_get_search_result_snippet        (SuperFilesFile *file, gpointer search_dir);

/* Debugging */
void                    super_files_file_dump                              (SuperFilesFile                   *file);

typedef struct SuperFilesFileDetails SuperFilesFileDetails;

struct SuperFilesFile {
	GObject parent_slot;
	SuperFilesFileDetails *details;
};

typedef struct {
	GObjectClass parent_slot;

	/* Subclasses can set this to something other than G_FILE_TYPE_UNKNOWN and
	   it will be used as the default file type. This is useful when creating
	   a "virtual" SuperFilesFile subclass that you can't actually get real
	   information about. For exaple SuperFilesDesktopDirectoryFile. */
	GFileType default_file_type; 
	
	/* Called when the file notices any change. */
	void                  (* changed)                (SuperFilesFile *file);

	/* Called periodically while directory deep count is being computed. */
	void                  (* updated_deep_count_in_progress) (SuperFilesFile *file);

	/* Virtual functions (mainly used for trash directory). */
	void                  (* monitor_add)            (SuperFilesFile           *file,
							  gconstpointer           client,
							  SuperFilesFileAttributes  attributes);
	void                  (* monitor_remove)         (SuperFilesFile           *file,
							  gconstpointer           client);
	void                  (* call_when_ready)        (SuperFilesFile           *file,
							  SuperFilesFileAttributes  attributes,
							  SuperFilesFileCallback    callback,
							  gpointer                callback_data);
	void                  (* cancel_call_when_ready) (SuperFilesFile           *file,
							  SuperFilesFileCallback    callback,
							  gpointer                callback_data);
	gboolean              (* check_if_ready)         (SuperFilesFile           *file,
							  SuperFilesFileAttributes  attributes);
	gboolean              (* get_item_count)         (SuperFilesFile           *file,
							  guint                  *count,
							  gboolean               *count_unreadable);
	SuperFilesRequestStatus (* get_deep_counts)        (SuperFilesFile           *file,
							  guint                  *directory_count,
							  guint                  *file_count,
							  guint                  *unreadable_directory_count,
                              guint                  *hidden_count,
							  goffset       *total_size);
	gboolean              (* get_date)               (SuperFilesFile           *file,
							  SuperFilesDateType        type,
							  time_t                 *date);
	char *                (* get_where_string)       (SuperFilesFile           *file);

	void                  (* set_metadata)           (SuperFilesFile           *file,
                                                      const char         *key,
                                                      const char         *value);
	void                  (* set_metadata_as_list)   (SuperFilesFile           *file,
                                                      const char         *key,
                                                      char              **value);
    gchar *               (* get_metadata)           (SuperFilesFile           *file,
                                                      const char         *key);
    gchar **              (* get_metadata_as_list)   (SuperFilesFile           *file,
                                                      const char         *key);
	void                  (* mount)                  (SuperFilesFile                   *file,
							  GMountOperation                *mount_op,
							  GCancellable                   *cancellable,
							  SuperFilesFileOperationCallback   callback,
							  gpointer                        callback_data);
	void                 (* unmount)                 (SuperFilesFile                   *file,
							  GMountOperation                *mount_op,
							  GCancellable                   *cancellable,
							  SuperFilesFileOperationCallback   callback,
							  gpointer                        callback_data);
	void                 (* eject)                   (SuperFilesFile                   *file,
							  GMountOperation                *mount_op,
							  GCancellable                   *cancellable,
							  SuperFilesFileOperationCallback   callback,
							  gpointer                        callback_data);

	void                  (* start)                  (SuperFilesFile                   *file,
							  GMountOperation                *start_op,
							  GCancellable                   *cancellable,
							  SuperFilesFileOperationCallback   callback,
							  gpointer                        callback_data);
	void                 (* stop)                    (SuperFilesFile                   *file,
							  GMountOperation                *mount_op,
							  GCancellable                   *cancellable,
							  SuperFilesFileOperationCallback   callback,
							  gpointer                        callback_data);

	void                 (* poll_for_media)          (SuperFilesFile                   *file);
} SuperFilesFileClass;

#define SUPER_FILES_FILE_URI(msg,f)                                    \
    {                                                           \
        gchar *uri = super_files_file_get_uri (SUPER_FILES_FILE (f));         \
        g_message ("%s: %p - %s", msg, f, uri);                 \
        g_free (uri);                                           \
    }                                                           \

#endif /* SUPER_FILES_FILE_H */
