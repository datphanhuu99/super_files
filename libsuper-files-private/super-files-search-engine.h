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

#ifndef SUPER_FILES_SEARCH_ENGINE_H
#define SUPER_FILES_SEARCH_ENGINE_H

#include <glib-object.h>
#include <libsuper-files-private/super-files-query.h>

#define SUPER_FILES_TYPE_SEARCH_ENGINE		(super_files_search_engine_get_type ())
#define SUPER_FILES_SEARCH_ENGINE(obj)		(G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_SEARCH_ENGINE, SuperFilesSearchEngine))
#define SUPER_FILES_SEARCH_ENGINE_CLASS(klass)	(G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_SEARCH_ENGINE, SuperFilesSearchEngineClass))
#define SUPER_FILES_IS_SEARCH_ENGINE(obj)		(G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_SEARCH_ENGINE))
#define SUPER_FILES_IS_SEARCH_ENGINE_CLASS(klass)	(G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_SEARCH_ENGINE))
#define SUPER_FILES_SEARCH_ENGINE_GET_CLASS(obj)    (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_SEARCH_ENGINE, SuperFilesSearchEngineClass))

typedef struct SuperFilesSearchEngineDetails SuperFilesSearchEngineDetails;

typedef struct SuperFilesSearchEngine {
	GObject parent;
	SuperFilesSearchEngineDetails *details;
} SuperFilesSearchEngine;

typedef struct {
	GObjectClass parent_class;
	
	/* VTable */
	void (*set_query) (SuperFilesSearchEngine *engine, SuperFilesQuery *query);
	void (*start) (SuperFilesSearchEngine *engine);
	void (*stop) (SuperFilesSearchEngine *engine);

	/* Signals */
	void (*hits_added) (SuperFilesSearchEngine *engine, GList *hit_infos);
	void (*hits_subtracted) (SuperFilesSearchEngine *engine, GList *hits);
	void (*finished) (SuperFilesSearchEngine *engine);
	void (*error) (SuperFilesSearchEngine *engine, const char *error_message);
} SuperFilesSearchEngineClass;

GType          super_files_search_engine_get_type  (void);
gboolean       super_files_search_engine_enabled (void);

SuperFilesSearchEngine* super_files_search_engine_new       (void);

void           super_files_search_engine_set_query (SuperFilesSearchEngine *engine, SuperFilesQuery *query);
void	       super_files_search_engine_start (SuperFilesSearchEngine *engine);
void	       super_files_search_engine_stop (SuperFilesSearchEngine *engine);

void	       super_files_search_engine_hits_added (SuperFilesSearchEngine *engine, GList *hits);
void	       super_files_search_engine_hits_subtracted (SuperFilesSearchEngine *engine, GList *hits);
void	       super_files_search_engine_finished (SuperFilesSearchEngine *engine);
void	       super_files_search_engine_error (SuperFilesSearchEngine *engine, const char *error_message);

typedef struct {
    gchar     *uri;           // The file uri;
    gchar     *snippet;          // List of hits.
    gint64     hits;
} FileSearchResult;

FileSearchResult *file_search_result_new     (gchar *uri, gchar *snippet);
void              file_search_result_free    (FileSearchResult *result);
void              file_search_result_add_hit (FileSearchResult *result);

gboolean       super_files_search_engine_check_filename_pattern (SuperFilesQuery   *query,
                                                          GError     **error);
gboolean       super_files_search_engine_check_content_pattern  (SuperFilesQuery   *query,
                                                          GError     **error);

void              super_files_search_engine_report_accounting (void);
#endif /* SUPER_FILES_SEARCH_ENGINE_H */
