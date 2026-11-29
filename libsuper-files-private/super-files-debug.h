/*
 * super-files-debug: debug loggers for super-files
 *
 * Copyright (C) 2007 Collabora Ltd.
 * Copyright (C) 2007 Nokia Corporation
 * Copyright (C) 2010 Red Hat, Inc.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * Based on Empathy's empathy-debug.
 */

#ifndef __SUPER_FILES_DEBUG_H__
#define __SUPER_FILES_DEBUG_H__

#include <config.h>
#include <glib.h>

G_BEGIN_DECLS

#ifdef ENABLE_DEBUG

typedef enum {
  SUPER_FILES_DEBUG_APPLICATION = 1 << 1,
  SUPER_FILES_DEBUG_BOOKMARKS = 1 << 2,
  SUPER_FILES_DEBUG_DBUS = 1 << 3,
  SUPER_FILES_DEBUG_DIRECTORY_VIEW = 1 << 4,
  SUPER_FILES_DEBUG_FILE = 1 << 5,
  SUPER_FILES_DEBUG_ICON_CONTAINER = 1 << 6,
  SUPER_FILES_DEBUG_ICON_VIEW = 1 << 7,
  SUPER_FILES_DEBUG_LIST_VIEW = 1 << 8,
  SUPER_FILES_DEBUG_MIME = 1 << 9,
  SUPER_FILES_DEBUG_PLACES = 1 << 10,
  SUPER_FILES_DEBUG_PREVIEWER = 1 << 11,
  SUPER_FILES_DEBUG_SMCLIENT = 1 << 12,
  SUPER_FILES_DEBUG_WINDOW = 1 << 13,
  SUPER_FILES_DEBUG_UNDO = 1 << 14,
  SUPER_FILES_DEBUG_ACTIONS = 1 << 15,
  SUPER_FILES_DEBUG_DESKTOP = 1 << 16,
  SUPER_FILES_DEBUG_THUMBNAILS = 1 << 17,
  SUPER_FILES_DEBUG_SEARCH = 1 << 18,
  SUPER_FILES_DEBUG_PREFERENCES = 1 << 19,
  SUPER_FILES_DEBUG_PREVIEW_PANE = 1 << 20
} DebugFlags;

void super_files_debug_set_flags (DebugFlags flags);
gboolean super_files_debug_flag_is_set (DebugFlags flag);

void super_files_debug_valist (DebugFlags flag,
                            const gchar *format, va_list args);

void super_files_debug (DebugFlags flag, const gchar *format, ...)
  G_GNUC_PRINTF (2, 3);

void super_files_debug_files (DebugFlags flag, GList *files,
                           const gchar *format, ...) G_GNUC_PRINTF (3, 4);

#ifdef DEBUG_FLAG

#define DEBUG(format, ...) \
  super_files_debug (DEBUG_FLAG, "%s: %s: " format, G_STRFUNC, G_STRLOC, \
                  ##__VA_ARGS__)

#define DEBUG_FILES(files, format, ...) \
  super_files_debug_files (DEBUG_FLAG, files, "%s:" format, G_STRFUNC, \
                        ##__VA_ARGS__)

#define DEBUGGING super_files_debug_flag_is_set(DEBUG_FLAG)

#endif /* DEBUG_FLAG */

#else /* ENABLE_DEBUG */

#ifdef DEBUG_FLAG

#define DEBUG(format, ...) \
  G_STMT_START { } G_STMT_END

#define DEBUG_FILES(files, format, ...) \
  G_STMT_START { } G_STMT_END

#define DEBUGGING 0

#endif /* DEBUG_FLAG */

#endif /* ENABLE_DEBUG */

G_END_DECLS

#endif /* __SUPER_FILES_DEBUG_H__ */
