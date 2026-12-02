/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-metadata.h: #defines and other metadata-related info
 
   Copyright (C) 2000 Eazel, Inc.
  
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
  
   Author: John Sullivan <sullivan@eazel.com>
*/

#ifndef SUPER_FILES_METADATA_H
#define SUPER_FILES_METADATA_H

/* Keys for getting/setting Super Files metadata. All metadata used in Super Files
 * should define its key here, so we can keep track of the whole set easily.
 * Any updates here needs to be added in super-files-metadata.c too.
 */

#include <glib.h>

/* Per-file */

#define SUPER_FILES_METADATA_KEY_DEFAULT_VIEW		 	"super-files-default-view"

#define SUPER_FILES_METADATA_KEY_LOCATION_BACKGROUND_COLOR 	"folder-background-color"
#define SUPER_FILES_METADATA_KEY_LOCATION_BACKGROUND_IMAGE 	"folder-background-image"

#define SUPER_FILES_METADATA_KEY_ICON_VIEW_ZOOM_LEVEL       	"super-files-icon-view-zoom-level"
#define SUPER_FILES_METADATA_KEY_ICON_VIEW_AUTO_LAYOUT      	"super-files-icon-view-auto-layout"
#define SUPER_FILES_METADATA_KEY_ICON_VIEW_SORT_BY          	"super-files-icon-view-sort-by"
#define SUPER_FILES_METADATA_KEY_ICON_VIEW_SORT_REVERSED    	"super-files-icon-view-sort-reversed"
#define SUPER_FILES_METADATA_KEY_ICON_VIEW_KEEP_ALIGNED            "super-files-icon-view-keep-aligned"
#define SUPER_FILES_METADATA_KEY_ICON_VIEW_LAYOUT_TIMESTAMP	"super-files-icon-view-layout-timestamp"

#define SUPER_FILES_METADATA_KEY_LIST_VIEW_ZOOM_LEVEL       	"super-files-list-view-zoom-level"
#define SUPER_FILES_METADATA_KEY_LIST_VIEW_SORT_COLUMN      	"super-files-list-view-sort-column"
#define SUPER_FILES_METADATA_KEY_LIST_VIEW_SORT_REVERSED    	"super-files-list-view-sort-reversed"
#define SUPER_FILES_METADATA_KEY_LIST_VIEW_VISIBLE_COLUMNS    	"super-files-list-view-visible-columns"
#define SUPER_FILES_METADATA_KEY_LIST_VIEW_COLUMN_ORDER    	"super-files-list-view-column-order"

#define SUPER_FILES_METADATA_KEY_COMPACT_VIEW_ZOOM_LEVEL		"super-files-compact-view-zoom-level"

#define SUPER_FILES_METADATA_KEY_WINDOW_GEOMETRY			"super-files-window-geometry"
#define SUPER_FILES_METADATA_KEY_WINDOW_SCROLL_POSITION		"super-files-window-scroll-position"
#define SUPER_FILES_METADATA_KEY_WINDOW_SHOW_HIDDEN_FILES		"super-files-window-show-hidden-files"
#define SUPER_FILES_METADATA_KEY_WINDOW_MAXIMIZED			"super-files-window-maximized"
#define SUPER_FILES_METADATA_KEY_WINDOW_STICKY			"super-files-window-sticky"
#define SUPER_FILES_METADATA_KEY_WINDOW_KEEP_ABOVE			"super-files-window-keep-above"
#define SUPER_FILES_METADATA_KEY_WINDOW_SHOW_PREVIEW_PANE      "super-files-window-show-preview-pane"

#define SUPER_FILES_METADATA_KEY_SIDEBAR_BACKGROUND_COLOR   	"super-files-sidebar-background-color"
#define SUPER_FILES_METADATA_KEY_SIDEBAR_BACKGROUND_IMAGE   	"super-files-sidebar-background-image"
#define SUPER_FILES_METADATA_KEY_SIDEBAR_BUTTONS			"super-files-sidebar-buttons"

#define SUPER_FILES_METADATA_KEY_ANNOTATION                    "annotation"

#define SUPER_FILES_METADATA_KEY_ICON_POSITION              	"super-files-icon-position"
#define SUPER_FILES_METADATA_KEY_ICON_POSITION_TIMESTAMP		"super-files-icon-position-timestamp"
#define SUPER_FILES_METADATA_KEY_ICON_SCALE                 	"icon-scale"
#define SUPER_FILES_METADATA_KEY_CUSTOM_ICON                	"custom-icon"
#define SUPER_FILES_METADATA_KEY_CUSTOM_ICON_NAME                	"custom-icon-name"
#define SUPER_FILES_METADATA_KEY_EMBLEMS				"emblems"

#define SUPER_FILES_METADATA_KEY_MONITOR               "monitor"
#define SUPER_FILES_METADATA_KEY_DESKTOP_GRID_HORIZONTAL  "desktop-horizontal"
#define SUPER_FILES_METADATA_KEY_SHOW_THUMBNAILS "show-thumbnails"
#define SUPER_FILES_METADATA_KEY_DESKTOP_GRID_ADJUST      "desktop-grid-adjust"

#define SUPER_FILES_METADATA_KEY_PINNED                   "pinned-to-top"
#define SUPER_FILES_METADATA_KEY_FAVORITE                 "xapp-favorite"
#define SUPER_FILES_METADATA_KEY_FAVORITE_AVAILABLE     "xapp-favorite-available"

guint super_files_metadata_get_id (const char *metadata);

#endif /* SUPER_FILES_METADATA_H */
