/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-mime-actions.h - uri-specific versions of mime action functions

   Copyright (C) 2000 Eazel, Inc.

   The Gnome Library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public License as
   published by the Free Software Foundation; either version 2 of the
   License, or (at your option) any later version.

   The Gnome Library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with the Gnome Library; see the file COPYING.LIB.  If not,
   write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
   Boston, MA 02110-1335, USA.

   Authors: Maciej Stachowiak <mjs@eazel.com>
*/

#ifndef SUPER_FILES_MIME_ACTIONS_H
#define SUPER_FILES_MIME_ACTIONS_H

#include <gio/gio.h>

#include <libsuper-files-private/super-files-file.h>

#include "super-files-window.h"

SuperFilesFileAttributes super_files_mime_actions_get_required_file_attributes (void);

GAppInfo *             super_files_mime_get_default_application_for_file     (SuperFilesFile            *file);
GList *                super_files_mime_get_applications_for_file            (SuperFilesFile            *file);

GAppInfo *             super_files_mime_get_default_application_for_files    (GList                   *files);
GList *                super_files_mime_get_applications_for_files           (GList                   *file);

gboolean               super_files_mime_file_opens_in_view                   (SuperFilesFile            *file);
gboolean               super_files_mime_file_opens_in_external_app           (SuperFilesFile            *file);
void                   super_files_mime_activate_files                       (GtkWindow               *parent_window,
									   SuperFilesWindowSlot      *slot,
									   GList                   *files,
									   const char              *launch_directory,
									   SuperFilesWindowOpenFlags  flags,
									   gboolean                 user_confirmation);
void                   super_files_mime_activate_file                        (GtkWindow               *parent_window,
									   SuperFilesWindowSlot      *slot_info,
									   SuperFilesFile            *file,
									   const char              *launch_directory,
									   SuperFilesWindowOpenFlags  flags);
void                   super_files_mime_launch_fm_and_select_file            (GFile *file);

#endif /* SUPER_FILES_MIME_ACTIONS_H */
