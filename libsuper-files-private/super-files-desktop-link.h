/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-desktop-link.h: Class that handles the links on the desktop
    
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

#ifndef SUPER_FILES_DESKTOP_LINK_H
#define SUPER_FILES_DESKTOP_LINK_H

#include <libsuper-files-private/super-files-file.h>
#include <gio/gio.h>

#define SUPER_FILES_TYPE_DESKTOP_LINK super_files_desktop_link_get_type()
#define SUPER_FILES_DESKTOP_LINK(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_DESKTOP_LINK, SuperFilesDesktopLink))
#define SUPER_FILES_DESKTOP_LINK_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_DESKTOP_LINK, SuperFilesDesktopLinkClass))
#define SUPER_FILES_IS_DESKTOP_LINK(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_DESKTOP_LINK))
#define SUPER_FILES_IS_DESKTOP_LINK_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_DESKTOP_LINK))
#define SUPER_FILES_DESKTOP_LINK_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_DESKTOP_LINK, SuperFilesDesktopLinkClass))

typedef struct SuperFilesDesktopLinkDetails SuperFilesDesktopLinkDetails;

typedef struct {
	GObject parent_slot;
	SuperFilesDesktopLinkDetails *details;
} SuperFilesDesktopLink;

typedef struct {
	GObjectClass parent_slot;
} SuperFilesDesktopLinkClass;

typedef enum {
	SUPER_FILES_DESKTOP_LINK_HOME,
	SUPER_FILES_DESKTOP_LINK_COMPUTER,
	SUPER_FILES_DESKTOP_LINK_TRASH,
	SUPER_FILES_DESKTOP_LINK_MOUNT,
	SUPER_FILES_DESKTOP_LINK_NETWORK
} SuperFilesDesktopLinkType;

GType   super_files_desktop_link_get_type (void);

SuperFilesDesktopLink *   super_files_desktop_link_new                     (SuperFilesDesktopLinkType  type);
SuperFilesDesktopLink *   super_files_desktop_link_new_from_mount          (GMount                 *mount);
SuperFilesDesktopLinkType super_files_desktop_link_get_link_type           (SuperFilesDesktopLink     *link);
SuperFilesFile *          super_files_desktop_link_get_file                (SuperFilesDesktopLink *link);
char *                  super_files_desktop_link_get_file_name           (SuperFilesDesktopLink     *link);
char *                  super_files_desktop_link_get_display_name        (SuperFilesDesktopLink     *link);
GIcon *                 super_files_desktop_link_get_icon                (SuperFilesDesktopLink     *link);
GFile *                 super_files_desktop_link_get_activation_location (SuperFilesDesktopLink     *link);
char *                  super_files_desktop_link_get_activation_uri      (SuperFilesDesktopLink     *link);
gboolean                super_files_desktop_link_get_date                (SuperFilesDesktopLink     *link,
								       SuperFilesDateType         date_type,
								       time_t                  *date);
GMount *                super_files_desktop_link_get_mount               (SuperFilesDesktopLink     *link);
gboolean                super_files_desktop_link_can_rename              (SuperFilesDesktopLink     *link);
gboolean                super_files_desktop_link_rename                  (SuperFilesDesktopLink     *link,
								       const char              *name);


#endif /* SUPER_FILES_DESKTOP_LINK_H */
