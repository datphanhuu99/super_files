/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * Copyright (C) 2005 Mr Jamie McCracken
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
 * Author: Jamie McCracken (jamiemcc@gnome.org)
 *
 */

#ifndef SUPER_FILES_SEARCH_ENGINE_TRACKER_H
#define SUPER_FILES_SEARCH_ENGINE_TRACKER_H

#include <libsuper-files-private/super-files-search-engine.h>

#define SUPER_FILES_TYPE_SEARCH_ENGINE_TRACKER		(super_files_search_engine_tracker_get_type ())
#define SUPER_FILES_SEARCH_ENGINE_TRACKER(obj)		(G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_SEARCH_ENGINE_TRACKER, SuperFilesSearchEngineTracker))
#define SUPER_FILES_SEARCH_ENGINE_TRACKER_CLASS(klass)	(G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_SEARCH_ENGINE_TRACKER, SuperFilesSearchEngineTrackerClass))
#define SUPER_FILES_IS_SEARCH_ENGINE_TRACKER(obj)		(G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_SEARCH_ENGINE_TRACKER))
#define SUPER_FILES_IS_SEARCH_ENGINE_TRACKER_CLASS(klass)	(G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_SEARCH_ENGINE_TRACKER))
#define SUPER_FILES_SEARCH_ENGINE_TRACKER_GET_CLASS(obj)   (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_SEARCH_ENGINE_TRACKER, SuperFilesSearchEngineTrackerClass))

typedef struct SuperFilesSearchEngineTrackerDetails SuperFilesSearchEngineTrackerDetails;

typedef struct SuperFilesSearchEngineTracker {
	SuperFilesSearchEngine parent;
	SuperFilesSearchEngineTrackerDetails *details;
} SuperFilesSearchEngineTracker;

typedef struct {
	SuperFilesSearchEngineClass parent_class;
} SuperFilesSearchEngineTrackerClass;

GType super_files_search_engine_tracker_get_type (void);

SuperFilesSearchEngine* super_files_search_engine_tracker_new (void);

#endif /* SUPER_FILES_SEARCH_ENGINE_TRACKER_H */
