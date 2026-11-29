/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-column-utilities.h - Utilities related to column specifications

   Copyright (C) 2004 Novell, Inc.

   The Gnome Library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public License as
   published by the Free Software Foundation; either version 2 of the
   License, or (at your option) any later version.

   The Gnome Library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with the Gnome Library; see the column COPYING.LIB.  If not,
   write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
   Boston, MA 02110-1335, USA.

   Authors: Dave Camp <dave@ximian.com>
*/

#ifndef SUPER_FILES_COLUMN_UTILITIES_H
#define SUPER_FILES_COLUMN_UTILITIES_H

#include <libsuper-files-extension/super-files-column.h>
#include <libsuper-files-private/super-files-file.h>

GList *super_files_get_all_columns       (void);
GList *super_files_get_common_columns    (void);
GList *super_files_get_columns_for_file (SuperFilesFile *file);
GList *super_files_column_list_copy      (GList       *columns);
void   super_files_column_list_free      (GList       *columns);

GList *super_files_sort_columns          (GList       *columns,
				       char       **column_order);


#endif /* SUPER_FILES_COLUMN_UTILITIES_H */
