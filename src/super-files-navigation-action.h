/* -*- Mode: C; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 8 -*- */

/*
 *  Super Files
 *
 *  Copyright (C) 2004 Red Hat, Inc.
 *  Copyright (C) 2003 Marco Pesenti Gritti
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
 *
 *  Based on ephy-navigation-action.h from Epiphany
 *
 *  Authors: Alexander Larsson <alexl@redhat.com>
 *           Marco Pesenti Gritti
 *
 */

#ifndef SUPER_FILES_NAVIGATION_ACTION_H
#define SUPER_FILES_NAVIGATION_ACTION_H

#include <gtk/gtk.h>

#define SUPER_FILES_TYPE_NAVIGATION_ACTION            (super_files_navigation_action_get_type ())
#define SUPER_FILES_NAVIGATION_ACTION(obj)            (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_NAVIGATION_ACTION, SuperFilesNavigationAction))
#define SUPER_FILES_NAVIGATION_ACTION_CLASS(klass)    (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_NAVIGATION_ACTION, SuperFilesNavigationActionClass))
#define SUPER_FILES_IS_NAVIGATION_ACTION(obj)         (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_NAVIGATION_ACTION))
#define SUPER_FILES_IS_NAVIGATION_ACTION_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((obj), SUPER_FILES_TYPE_NAVIGATION_ACTION))
#define SUPER_FILES_NAVIGATION_ACTION_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS((obj), SUPER_FILES_TYPE_NAVIGATION_ACTION, SuperFilesNavigationActionClass))

typedef struct _SuperFilesNavigationAction       SuperFilesNavigationAction;
typedef struct _SuperFilesNavigationActionClass  SuperFilesNavigationActionClass;
typedef struct SuperFilesNavigationActionPrivate SuperFilesNavigationActionPrivate;

typedef enum
{
    SUPER_FILES_NAVIGATION_DIRECTION_BACK,
    SUPER_FILES_NAVIGATION_DIRECTION_FORWARD,
    SUPER_FILES_NAVIGATION_DIRECTION_UP,
    SUPER_FILES_NAVIGATION_DIRECTION_RELOAD,
    SUPER_FILES_NAVIGATION_DIRECTION_HOME,
    SUPER_FILES_NAVIGATION_DIRECTION_COMPUTER,
    SUPER_FILES_NAVIGATION_DIRECTION_EDIT,

} SuperFilesNavigationDirection;

struct _SuperFilesNavigationAction
{
	GtkAction parent;
	
	/*< private >*/
	SuperFilesNavigationActionPrivate *priv;
};

struct _SuperFilesNavigationActionClass
{
	GtkActionClass parent_class;
};

GType    super_files_navigation_action_get_type   (void);

#endif
