/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/*
 * Super Files
 *
 * Copyright (C) 2005 Red Hat, Inc.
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
 * Author:  Alexander Larsson <alexl@redhat.com>
 */

#ifndef SUPER_FILES_WINDOW_BOOKMARKS_H
#define SUPER_FILES_WINDOW_BOOKMARKS_H

#include <libsuper-files-private/super-files-bookmark.h>
#include <super-files-window.h>
#include "super-files-bookmark-list.h"

void                  super_files_bookmarks_exiting                        (void);
void                  super_files_window_add_bookmark_for_current_location (SuperFilesWindow *window);
void                  super_files_window_edit_bookmarks                    (SuperFilesWindow *window);
void                  super_files_window_initialize_bookmarks_menu         (SuperFilesWindow *window);

#endif
