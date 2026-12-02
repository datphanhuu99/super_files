/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-empty-view.h - interface for empty view of directory.

   Copyright (C) 2006 Free Software Foundation, Inc.
   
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

   Authors: Christian Neumair <chris@gnome-de.org>
*/

#ifndef SUPER_FILES_EMPTY_VIEW_H
#define SUPER_FILES_EMPTY_VIEW_H

#include "super-files-view.h"

#define SUPER_FILES_TYPE_EMPTY_VIEW super_files_empty_view_get_type()
#define SUPER_FILES_EMPTY_VIEW(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_EMPTY_VIEW, SuperFilesEmptyView))
#define SUPER_FILES_EMPTY_VIEW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_EMPTY_VIEW, SuperFilesEmptyViewClass))
#define SUPER_FILES_IS_EMPTY_VIEW(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_EMPTY_VIEW))
#define SUPER_FILES_IS_EMPTY_VIEW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_EMPTY_VIEW))
#define SUPER_FILES_EMPTY_VIEW_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_EMPTY_VIEW, SuperFilesEmptyViewClass))

#define SUPER_FILES_EMPTY_VIEW_ID "OAFIID:SuperFiles_File_Manager_Empty_View"

typedef struct SuperFilesEmptyViewDetails SuperFilesEmptyViewDetails;

typedef struct {
	SuperFilesView parent_instance;
	SuperFilesEmptyViewDetails *details;
} SuperFilesEmptyView;

typedef struct {
	SuperFilesViewClass parent_class;
} SuperFilesEmptyViewClass;

GType super_files_empty_view_get_type (void);
void  super_files_empty_view_register (void);

#endif /* SUPER_FILES_EMPTY_VIEW_H */
