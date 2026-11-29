/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-desktop-directory.h: Subclass of SuperFilesDirectory to implement
   a virtual directory consisting of the desktop directory and the desktop
   icons
 
   Copyright (C) 2003 Red Hat, Inc.
  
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
  
   Author: Alexander Larsson <alexl@redhat.com>
*/

#ifndef SUPER_FILES_DESKTOP_DIRECTORY_H
#define SUPER_FILES_DESKTOP_DIRECTORY_H

#include <libsuper-files-private/super-files-directory.h>

#define SUPER_FILES_TYPE_DESKTOP_DIRECTORY super_files_desktop_directory_get_type()
#define SUPER_FILES_DESKTOP_DIRECTORY(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_DESKTOP_DIRECTORY, SuperFilesDesktopDirectory))
#define SUPER_FILES_DESKTOP_DIRECTORY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_DESKTOP_DIRECTORY, SuperFilesDesktopDirectoryClass))
#define SUPER_FILES_IS_DESKTOP_DIRECTORY(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_DESKTOP_DIRECTORY))
#define SUPER_FILES_IS_DESKTOP_DIRECTORY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_DESKTOP_DIRECTORY))
#define SUPER_FILES_DESKTOP_DIRECTORY_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_DESKTOP_DIRECTORY, SuperFilesDesktopDirectoryClass))

typedef struct SuperFilesDesktopDirectoryDetails SuperFilesDesktopDirectoryDetails;

typedef struct {
	SuperFilesDirectory parent_slot;
	SuperFilesDesktopDirectoryDetails *details;
    gint display_number;
} SuperFilesDesktopDirectory;

typedef struct {
	SuperFilesDirectoryClass parent_slot;

} SuperFilesDesktopDirectoryClass;

GType   super_files_desktop_directory_get_type             (void);
SuperFilesDirectory * super_files_desktop_directory_get_real_directory   (SuperFilesDesktopDirectory *desktop_directory);

#endif /* SUPER_FILES_DESKTOP_DIRECTORY_H */
