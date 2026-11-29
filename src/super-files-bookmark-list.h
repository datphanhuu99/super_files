/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/*
 * Super Files
 *
 * Copyright (C) 1999, 2000 Eazel, Inc.
 *
 * Super Files is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * Super Files is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 *
 * Authors: John Sullivan <sullivan@eazel.com>
 */

/* super-files-bookmark-list.h - interface for centralized list of bookmarks.
 */

#ifndef SUPER_FILES_BOOKMARK_LIST_H
#define SUPER_FILES_BOOKMARK_LIST_H

#include <libsuper-files-private/super-files-bookmark.h>
#include <gio/gio.h>
#include <gio/gunixmounts.h>

typedef struct SuperFilesBookmarkList SuperFilesBookmarkList;
typedef struct SuperFilesBookmarkListClass SuperFilesBookmarkListClass;

#define SUPER_FILES_TYPE_BOOKMARK_LIST super_files_bookmark_list_get_type()
#define SUPER_FILES_BOOKMARK_LIST(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_BOOKMARK_LIST, SuperFilesBookmarkList))
#define SUPER_FILES_BOOKMARK_LIST_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_BOOKMARK_LIST, SuperFilesBookmarkListClass))
#define SUPER_FILES_IS_BOOKMARK_LIST(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_BOOKMARK_LIST))
#define SUPER_FILES_IS_BOOKMARK_LIST_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_BOOKMARK_LIST))
#define SUPER_FILES_BOOKMARK_LIST_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_BOOKMARK_LIST, SuperFilesBookmarkListClass))

struct SuperFilesBookmarkList {
	GObject object;

	GList *list; 
	GFileMonitor *monitor;
	GQueue *pending_ops;
    GVolumeMonitor *volume_monitor;
    GUnixMountMonitor *unix_mount_monitor;

    guint idle_notify_id;
};

struct SuperFilesBookmarkListClass {
	GObjectClass parent_class;
	void (* changed) (SuperFilesBookmarkList *bookmarks);
};

GType                   super_files_bookmark_list_get_type            (void);
SuperFilesBookmarkList *  super_files_bookmark_list_get_default                 (void);
void                    super_files_bookmark_list_append              (SuperFilesBookmarkList   *bookmarks,
								    SuperFilesBookmark *bookmark);
gboolean                super_files_bookmark_list_contains            (SuperFilesBookmarkList   *bookmarks,
								    SuperFilesBookmark *bookmark);
void                    super_files_bookmark_list_delete_item_at      (SuperFilesBookmarkList   *bookmarks,
								    guint                   index);
void                    super_files_bookmark_list_delete_items_with_uri (SuperFilesBookmarkList *bookmarks,
								    const char		   *uri);
void                    super_files_bookmark_list_insert_item         (SuperFilesBookmarkList   *bookmarks,
								    SuperFilesBookmark *bookmark,
								    guint                   index);
GList *                 super_files_bookmark_list_get_for_uri         (SuperFilesBookmarkList   *bookmarks,
                                                                const char *uri);
guint                   super_files_bookmark_list_length              (SuperFilesBookmarkList   *bookmarks);
SuperFilesBookmark *      super_files_bookmark_list_item_at             (SuperFilesBookmarkList   *bookmarks,
								    guint                   index);
void                    super_files_bookmark_list_move_item           (SuperFilesBookmarkList *bookmarks,
								    guint                 index,
								    guint                 destination);
void                    super_files_bookmark_list_sort_ascending           (SuperFilesBookmarkList *bookmarks);
void                    super_files_bookmark_list_set_window_geometry (SuperFilesBookmarkList   *bookmarks,
								    const char             *geometry);
const char *            super_files_bookmark_list_get_window_geometry (SuperFilesBookmarkList   *bookmarks);

#endif /* SUPER_FILES_BOOKMARK_LIST_H */
