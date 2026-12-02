/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * Copyright (C) 2005 Novell, Inc.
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
 * You should have received a copy of the GNU General Public
 * License along with this program; see the file COPYING.  If not,
 * write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Author: Anders Carlsson <andersca@imendio.com>
 *
 */

#ifndef SUPER_FILES_QUERY_H
#define SUPER_FILES_QUERY_H

#include <glib-object.h>

#define SUPER_FILES_TYPE_QUERY		(super_files_query_get_type ())
#define SUPER_FILES_QUERY(obj)		(G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_QUERY, SuperFilesQuery))
#define SUPER_FILES_QUERY_CLASS(klass)	(G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_QUERY, SuperFilesQueryClass))
#define SUPER_FILES_IS_QUERY(obj)		(G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_QUERY))
#define SUPER_FILES_IS_QUERY_CLASS(klass)	(G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_QUERY))
#define SUPER_FILES_QUERY_GET_CLASS(obj)    (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_QUERY, SuperFilesQueryClass))

typedef struct SuperFilesQueryDetails SuperFilesQueryDetails;

typedef struct SuperFilesQuery {
	GObject parent;
	SuperFilesQueryDetails *details;
} SuperFilesQuery;

typedef struct {
	GObjectClass parent_class;
} SuperFilesQueryClass;

GType          super_files_query_get_type (void);
gboolean       super_files_query_enabled  (void);

SuperFilesQuery* super_files_query_new      (void);

char *         super_files_query_get_file_pattern (SuperFilesQuery *query);
void           super_files_query_set_file_pattern (SuperFilesQuery *query, const char *text);

char *         super_files_query_get_content_pattern (SuperFilesQuery *query);
void           super_files_query_set_content_pattern (SuperFilesQuery *query, const char *text);
gboolean       super_files_query_has_content_pattern (SuperFilesQuery *query);

char *         super_files_query_get_location       (SuperFilesQuery *query);
void           super_files_query_set_location       (SuperFilesQuery *query, const char *uri);

GList *        super_files_query_get_mime_types     (SuperFilesQuery *query);
void           super_files_query_set_mime_types     (SuperFilesQuery *query, GList *mime_types);
void           super_files_query_add_mime_type      (SuperFilesQuery *query, const char *mime_type);

void           super_files_query_set_show_hidden    (SuperFilesQuery *query, gboolean hidden);
gboolean       super_files_query_get_show_hidden    (SuperFilesQuery *query);

gboolean       super_files_query_get_file_case_sensitive (SuperFilesQuery *query);
void           super_files_query_set_file_case_sensitive (SuperFilesQuery *query, gboolean case_sensitive);

gboolean       super_files_query_get_content_case_sensitive (SuperFilesQuery *query);
void           super_files_query_set_content_case_sensitive (SuperFilesQuery *query, gboolean case_sensitive);

gboolean       super_files_query_get_use_file_regex      (SuperFilesQuery *query);
void           super_files_query_set_use_file_regex      (SuperFilesQuery *query, gboolean file_use_regex);

gboolean       super_files_query_get_use_content_regex      (SuperFilesQuery *query);
void           super_files_query_set_use_content_regex      (SuperFilesQuery *query, gboolean content_use_regex);

gboolean       super_files_query_get_recurse         (SuperFilesQuery *query);
void           super_files_query_set_recurse         (SuperFilesQuery *query, gboolean recurse);

char *         super_files_query_to_readable_string (SuperFilesQuery *query);
SuperFilesQuery *super_files_query_load               (char *file);
gboolean       super_files_query_save               (SuperFilesQuery *query, char *file);

#endif /* SUPER_FILES_QUERY_H */
