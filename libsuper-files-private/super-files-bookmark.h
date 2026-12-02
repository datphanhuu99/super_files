/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-bookmark.h - implementation of individual bookmarks.
 *
 * Copyright (C) 1999, 2000 Eazel, Inc.
 * Copyright (C) 2011, Red Hat, Inc.
 *
 * The Gnome Library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * The Gnome Library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with the Gnome Library; see the file COPYING.LIB.  If not,
 * write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Authors: John Sullivan <sullivan@eazel.com>
 *          Cosimo Cecchi <cosimoc@redhat.com>
 */

#ifndef SUPER_FILES_BOOKMARK_H
#define SUPER_FILES_BOOKMARK_H

#include <gtk/gtk.h>
#include <gio/gio.h>
typedef struct SuperFilesBookmark SuperFilesBookmark;

#define SUPER_FILES_TYPE_BOOKMARK super_files_bookmark_get_type()
#define SUPER_FILES_BOOKMARK(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_BOOKMARK, SuperFilesBookmark))
#define SUPER_FILES_BOOKMARK_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_BOOKMARK, SuperFilesBookmarkClass))
#define SUPER_FILES_IS_BOOKMARK(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_BOOKMARK))
#define SUPER_FILES_IS_BOOKMARK_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_BOOKMARK))
#define SUPER_FILES_BOOKMARK_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_BOOKMARK, SuperFilesBookmarkClass))

typedef struct SuperFilesBookmarkDetails SuperFilesBookmarkDetails;

struct SuperFilesBookmark {
	GObject object;
	SuperFilesBookmarkDetails *details;
};

typedef struct
{
  gchar  *bookmark_name;
  gchar **emblems;
} SuperFilesBookmarkMetadata;

struct SuperFilesBookmarkClass {
	GObjectClass parent_class;

	/* Signals that clients can connect to. */

	/* The contents-changed signal is emitted when the bookmark's contents
	 * (custom name or URI) changed.
	 */
	void	(* contents_changed) (SuperFilesBookmark *bookmark);
};

typedef struct SuperFilesBookmarkClass SuperFilesBookmarkClass;

GType                 super_files_bookmark_get_type               (void);
SuperFilesBookmark *    super_files_bookmark_new                    (GFile                *location,
                                                        const char           *custom_name,
                                                        const char           *icon_name,
                                                        SuperFilesBookmarkMetadata *md);
SuperFilesBookmark *    super_files_bookmark_copy                   (SuperFilesBookmark      *bookmark);
const char *          super_files_bookmark_get_name               (SuperFilesBookmark      *bookmark);
GFile *               super_files_bookmark_get_location           (SuperFilesBookmark      *bookmark);
char *                super_files_bookmark_get_uri                (SuperFilesBookmark      *bookmark);
gchar *               super_files_bookmark_get_icon_name          (SuperFilesBookmark      *bookmark);
gboolean	      super_files_bookmark_get_has_custom_name    (SuperFilesBookmark      *bookmark);
void                  super_files_bookmark_set_custom_name        (SuperFilesBookmark      *bookmark,
								const char            *new_name);		
gboolean              super_files_bookmark_uri_get_exists         (SuperFilesBookmark      *bookmark);
void                  super_files_bookmark_update_exists          (SuperFilesBookmark      *bookmark);
void                  super_files_bookmark_inherit_exists         (SuperFilesBookmark      *bookmark,
                                                            SuperFilesBookmark      *previous);
int                   super_files_bookmark_compare_with           (gconstpointer          a,
								gconstpointer          b);
int                   super_files_bookmark_compare_uris           (gconstpointer          a,
								gconstpointer          b);

void                  super_files_bookmark_set_scroll_pos         (SuperFilesBookmark      *bookmark,
								const char            *uri);
char *                super_files_bookmark_get_scroll_pos         (SuperFilesBookmark      *bookmark);


/* Helper functions for displaying bookmarks */
GtkWidget *           super_files_bookmark_menu_item_new          (SuperFilesBookmark      *bookmark);

void                  super_files_bookmark_connect                (SuperFilesBookmark *bookmark);

/* Bookmark metadata struct functions */

SuperFilesBookmarkMetadata *super_files_bookmark_get_updated_metadata   (SuperFilesBookmark  *bookmark);
SuperFilesBookmarkMetadata *super_files_bookmark_get_current_metadata   (SuperFilesBookmark  *bookmark);
gboolean              super_files_bookmark_metadata_compare       (SuperFilesBookmarkMetadata *d1,
                                                            SuperFilesBookmarkMetadata *d2);
SuperFilesBookmarkMetadata *super_files_bookmark_metadata_new           (void);
SuperFilesBookmarkMetadata *super_files_bookmark_metadata_copy          (SuperFilesBookmarkMetadata *meta);
void                  super_files_bookmark_metadata_free          (SuperFilesBookmarkMetadata *metadata);

#endif /* SUPER_FILES_BOOKMARK_H */
