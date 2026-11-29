/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-directory-private.h: Super Files directory model.
 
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

#include <gio/gio.h>
#include <eel/eel-vfs-extensions.h>
#include <libsuper-files-private/super-files-directory.h>
#include <libsuper-files-private/super-files-file-queue.h>
#include <libsuper-files-private/super-files-file.h>
#include <libsuper-files-private/super-files-monitor.h>
#include <libsuper-files-extension/super-files-info-provider.h>

typedef struct LinkInfoReadState LinkInfoReadState;
typedef struct FileMonitors FileMonitors;
typedef struct DirectoryLoadState DirectoryLoadState;
typedef struct DirectoryCountState DirectoryCountState;
typedef struct DeepCountState DeepCountState;
typedef struct GetInfoState GetInfoState;
typedef struct NewFilesState NewFilesState;
typedef struct MimeListState MimeListState;
typedef struct ThumbnailState ThumbnailState;
typedef struct MountState MountState;
typedef struct FilesystemInfoState FilesystemInfoState;
typedef struct FavoriteCheckState FavoriteCheckState;

typedef enum {
	REQUEST_LINK_INFO,
	REQUEST_DEEP_COUNT,
	REQUEST_DIRECTORY_COUNT,
	REQUEST_FILE_INFO,
	REQUEST_FILE_LIST, /* always FALSE if file != NULL */
	REQUEST_MIME_LIST,
	REQUEST_EXTENSION_INFO,
	REQUEST_THUMBNAIL,
	REQUEST_MOUNT,
	REQUEST_FILESYSTEM_INFO,
    REQUEST_FAVORITE_CHECK,
	REQUEST_TYPE_LAST
} RequestType;

/* A request for information about one or more files. */
typedef guint32 Request;
typedef gint32 RequestCounter[REQUEST_TYPE_LAST];

#define REQUEST_WANTS_TYPE(request, type) ((request) & (1<<(type)))
#define REQUEST_SET_TYPE(request, type) (request) |= (1<<(type))

struct SuperFilesDirectoryDetails
{
	/* The location. */
	GFile *location;

	/* The file objects. */
	SuperFilesFile *as_file;
	GList *file_list;
	GHashTable *file_hash;

	/* Queues of files needing some I/O done. */
	SuperFilesFileQueue *high_priority_queue;
	SuperFilesFileQueue *low_priority_queue;
	SuperFilesFileQueue *extension_queue;

	/* These lists are going to be pretty short.  If we think they
	 * are going to get big, we can use hash tables instead.
	 */
	GList *call_when_ready_list;
	RequestCounter call_when_ready_counters;
	GList *monitor_list;
	RequestCounter monitor_counters;
	guint call_ready_idle_id;

	SuperFilesMonitor *monitor;
	gulong 		 mime_db_monitor;

	gboolean in_async_service_loop;
	gboolean state_changed;

	gboolean file_list_monitored;
	gboolean directory_loaded;
	gboolean directory_loaded_sent_notification;
	DirectoryLoadState *directory_load_in_progress;

	GList *pending_file_info; /* list of GnomeVFSFileInfo's that are pending */
	int confirmed_file_count;
        guint dequeue_pending_idle_id;

	GList *new_files_in_progress; /* list of NewFilesState * */

	/* List of GFile's that received CHANGE events while new files were being added in
	 * that same folder. We will process this CHANGE events after new_files_in_progress
	 * list is finished. See Bug 703179 for a case when this happens. */
	GList *new_files_in_progress_changes;

	DirectoryCountState *count_in_progress;

	SuperFilesFile *deep_count_file;
	DeepCountState *deep_count_in_progress;

	MimeListState *mime_list_in_progress;

	SuperFilesFile *get_info_file;
	GetInfoState *get_info_in_progress;

    SuperFilesFile *favorite_check_file;
    FavoriteCheckState *favorite_check_in_progress;
    guint favorite_check_idle_id;

	SuperFilesFile *extension_info_file;
	SuperFilesInfoProvider *extension_info_provider;
	SuperFilesOperationHandle *extension_info_in_progress;
	guint extension_info_idle;
    GClosure * extension_info_closure;

	ThumbnailState *thumbnail_state;

	MountState *mount_state;

	FilesystemInfoState *filesystem_info_state;

	LinkInfoReadState *link_info_read_state;

	GList *file_operations_in_progress; /* list of FileOperation * */

    gint max_deferred_file_count;
    gint early_load_file_count;
};

SuperFilesDirectory *super_files_directory_get_existing                    (GFile                     *location);

/* async. interface */
void               super_files_directory_async_state_changed             (SuperFilesDirectory         *directory);
void               super_files_directory_call_when_ready_internal        (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file,
								       SuperFilesFileAttributes     file_attributes,
								       gboolean                   wait_for_file_list,
								       SuperFilesDirectoryCallback  directory_callback,
								       SuperFilesFileCallback       file_callback,
								       gpointer                   callback_data);
gboolean           super_files_directory_check_if_ready_internal         (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file,
								       SuperFilesFileAttributes     file_attributes);
void               super_files_directory_cancel_callback_internal        (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file,
								       SuperFilesDirectoryCallback  directory_callback,
								       SuperFilesFileCallback       file_callback,
								       gpointer                   callback_data);
void               super_files_directory_monitor_add_internal            (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file,
								       gconstpointer              client,
								       gboolean                   monitor_hidden_files,
								       SuperFilesFileAttributes     attributes,
								       SuperFilesDirectoryCallback  callback,
								       gpointer                   callback_data);
void               super_files_directory_monitor_remove_internal         (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file,
								       gconstpointer              client);
void               super_files_directory_get_info_for_new_files          (SuperFilesDirectory         *directory,
								       GList                     *vfs_uris);
SuperFilesFile *     super_files_directory_get_existing_corresponding_file (SuperFilesDirectory         *directory);
void               super_files_directory_invalidate_count_and_mime_list  (SuperFilesDirectory         *directory);
gboolean           super_files_directory_is_file_list_monitored          (SuperFilesDirectory         *directory);
gboolean           super_files_directory_is_anyone_monitoring_file_list  (SuperFilesDirectory         *directory);
gboolean           super_files_directory_has_active_request_for_file     (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file);
void               super_files_directory_remove_file_monitor_link        (SuperFilesDirectory         *directory,
								       GList                     *link);
void               super_files_directory_schedule_dequeue_pending        (SuperFilesDirectory         *directory);
void               super_files_directory_stop_monitoring_file_list       (SuperFilesDirectory         *directory);
void               super_files_directory_cancel                          (SuperFilesDirectory         *directory);
void               super_files_async_destroying_file                     (SuperFilesFile              *file);
void               super_files_directory_force_reload_internal           (SuperFilesDirectory         *directory,
								       SuperFilesFileAttributes     file_attributes);
void               super_files_directory_cancel_loading_file_attributes  (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file,
								       SuperFilesFileAttributes     file_attributes);

/* Calls shared between directory, file, and async. code. */
void               super_files_directory_emit_files_added                (SuperFilesDirectory         *directory,
								       GList                     *added_files);
void               super_files_directory_emit_files_changed              (SuperFilesDirectory         *directory,
								       GList                     *changed_files);
void               super_files_directory_emit_change_signals             (SuperFilesDirectory         *directory,
								       GList                     *changed_files);
void               emit_change_signals_for_all_files		      (SuperFilesDirectory	 *directory);
void               emit_change_signals_for_all_files_in_all_directories (void);
void               super_files_directory_emit_done_loading               (SuperFilesDirectory         *directory);
void               super_files_directory_emit_load_error                 (SuperFilesDirectory         *directory,
								       GError                    *error);
SuperFilesDirectory *super_files_directory_get_internal                    (GFile                     *location,
								       gboolean                   create);
char *             super_files_directory_get_name_for_self_as_new_file   (SuperFilesDirectory         *directory);
Request            super_files_directory_set_up_request                  (SuperFilesFileAttributes     file_attributes);

/* Interface to the file list. */
SuperFilesFile *     super_files_directory_find_file_by_name               (SuperFilesDirectory         *directory,
								       const char                *filename);
SuperFilesFile *     super_files_directory_find_file_by_internal_filename  (SuperFilesDirectory         *directory,
								       const char                *internal_filename);

void               super_files_directory_remove_file                     (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file);
FileMonitors *     super_files_directory_remove_file_monitors            (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file);
void               super_files_directory_add_file_monitors               (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file,
								       FileMonitors              *monitors);
void               super_files_directory_add_file                        (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file);
GList *            super_files_directory_begin_file_name_change          (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file);
void               super_files_directory_end_file_name_change            (SuperFilesDirectory         *directory,
								       SuperFilesFile              *file,
								       GList                     *node);
void               super_files_directory_moved                           (const char                *from_uri,
								       const char                *to_uri);
/* Interface to the work queue. */

void               super_files_directory_add_file_to_work_queue          (SuperFilesDirectory *directory,
								       SuperFilesFile *file);
void               super_files_directory_remove_file_from_work_queue     (SuperFilesDirectory *directory,
								       SuperFilesFile *file);


/* debugging functions */
int                super_files_directory_number_outstanding              (void);
