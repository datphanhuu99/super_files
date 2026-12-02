/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* fm-icon-container.h - the container widget for file manager icons

   Copyright (C) 2002 Sun Microsystems, Inc.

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

   Author: Michael Meeks <michael@ximian.com>
*/

#ifndef SUPER_FILES_ICON_VIEW_CONTAINER_H
#define SUPER_FILES_ICON_VIEW_CONTAINER_H

#include "super-files-icon-view.h"

#include <libsuper-files-private/super-files-icon-private.h>

typedef struct SuperFilesIconViewContainer SuperFilesIconViewContainer;
typedef struct SuperFilesIconViewContainerClass SuperFilesIconViewContainerClass;

#define SUPER_FILES_TYPE_ICON_VIEW_CONTAINER super_files_icon_view_container_get_type()
#define SUPER_FILES_ICON_VIEW_CONTAINER(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_ICON_VIEW_CONTAINER, SuperFilesIconViewContainer))
#define SUPER_FILES_ICON_VIEW_CONTAINER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_ICON_VIEW_CONTAINER, SuperFilesIconViewContainerClass))
#define SUPER_FILES_IS_ICON_VIEW_CONTAINER(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_ICON_VIEW_CONTAINER))
#define SUPER_FILES_IS_ICON_VIEW_CONTAINER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_ICON_VIEW_CONTAINER))
#define SUPER_FILES_ICON_VIEW_CONTAINER_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_ICON_VIEW_CONTAINER, SuperFilesIconViewContainerClass))

typedef struct SuperFilesIconViewContainerDetails SuperFilesIconViewContainerDetails;

struct SuperFilesIconViewContainer {
	SuperFilesIconContainer parent;

	SuperFilesIconView *view;
	gboolean    sort_for_desktop;
};

struct SuperFilesIconViewContainerClass {
	SuperFilesIconContainerClass parent_class;
};

GType                  super_files_icon_view_container_get_type         (void);
SuperFilesIconContainer *super_files_icon_view_container_construct        (SuperFilesIconViewContainer *icon_container,
                                                              SuperFilesIconView          *view,
                                                              gboolean               is_desktop);
SuperFilesIconContainer *super_files_icon_view_container_new              (SuperFilesIconView          *view,
                                                              gboolean               is_desktop);
void                   super_files_icon_view_container_set_sort_desktop (SuperFilesIconViewContainer *container,
								      gboolean         desktop);

#endif /* SUPER_FILES_ICON_VIEW_CONTAINER_H */
