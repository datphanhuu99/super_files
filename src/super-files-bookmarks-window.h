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

/* super-files-bookmarks-window.h - interface for bookmark-editing window.
 */

#ifndef SUPER_FILES_BOOKMARKS_WINDOW_H
#define SUPER_FILES_BOOKMARKS_WINDOW_H

#include <gtk/gtk.h>
#include "super-files-bookmark-list.h"

GtkWindow *create_bookmarks_window                 (SuperFilesBookmarkList *bookmarks,
						    GObject              *undo_manager_source);
void       super_files_bookmarks_window_save_geometry (GtkWindow            *window);
void	   edit_bookmarks_dialog_set_signals	   (GObject 		 *undo_manager_source);

#endif /* SUPER_FILES_BOOKMARKS_WINDOW_H */
