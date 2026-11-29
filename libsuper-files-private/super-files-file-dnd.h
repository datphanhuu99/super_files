/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/* super-files-file-drag.h - Drag & drop handling code that operated on
   SuperFilesFile objects.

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

   Authors: Pavel Cisler <pavel@eazel.com>,
*/

#ifndef SUPER_FILES_FILE_DND_H
#define SUPER_FILES_FILE_DND_H

#include <libsuper-files-private/super-files-dnd.h>
#include <libsuper-files-private/super-files-file.h>

#define SUPER_FILES_FILE_DND_ERASE_KEYWORD "erase"

gboolean super_files_drag_can_accept_item              (SuperFilesFile *drop_target_item,
						     const char   *item_uri);
gboolean super_files_drag_can_accept_items             (SuperFilesFile *drop_target_item,
						     const GList  *items);
gboolean super_files_drag_can_accept_info              (SuperFilesFile *drop_target_item,
						     SuperFilesIconDndTargetType drag_type,
						     const GList *items);

#endif /* SUPER_FILES_FILE_DND_H */

