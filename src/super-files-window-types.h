/* -*- Mode: C; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 8 -*- */

/*
 *  super-files-window-types: typedefs for window-related types.
 *
 *  Copyright (C) 1999, 2000, 2010 Red Hat, Inc.
 *  Copyright (C) 1999, 2000, 2001 Eazel, Inc.
 *
 *  Super Files is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License as
 *  published by the Free Software Foundation; either version 2 of the
 *  License, or (at your option) any later version.
 *
 *  Super Files is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 *
 *  Authors: Elliot Lee <sopwith@redhat.com>
 *           Darin Adler <darin@bentspoon.com>
 *
 */

#ifndef __SUPER_FILES_WINDOW_TYPES_H__
#define __SUPER_FILES_WINDOW_TYPES_H__

typedef struct _SuperFilesWindowPane SuperFilesWindowPane;
typedef struct _SuperFilesWindowPaneClass SuperFilesWindowPaneClass;

typedef struct SuperFilesWindow SuperFilesWindow;

typedef struct SuperFilesWindowSlot SuperFilesWindowSlot;
typedef struct SuperFilesWindowSlotClass SuperFilesWindowSlotClass;

typedef void (* SuperFilesWindowGoToCallback) (SuperFilesWindow *window,
                                             GError *error,
                                             gpointer user_data);

typedef enum {
        SUPER_FILES_WINDOW_OPEN_FLAG_CLOSE_BEHIND = 1<<0,
        SUPER_FILES_WINDOW_OPEN_FLAG_NEW_WINDOW = 1<<1,
        SUPER_FILES_WINDOW_OPEN_FLAG_NEW_TAB = 1<<2,
        SUPER_FILES_WINDOW_OPEN_FLAG_SEARCH = 1<<3,
        SUPER_FILES_WINDOW_OPEN_FLAG_MOUNT = 1<<4
} SuperFilesWindowOpenFlags;

#endif /* __SUPER_FILES_WINDOW_TYPES_H__ */
