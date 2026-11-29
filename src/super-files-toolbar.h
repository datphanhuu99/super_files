/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/*
 * Super Files
 *
 * Copyright (C) 2011, Red Hat, Inc.
 *
 * Super Files is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * Super Files is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 *
 * Author: Cosimo Cecchi <cosimoc@redhat.com>
 *
 */

#ifndef __SUPER_FILES_TOOLBAR_H__
#define __SUPER_FILES_TOOLBAR_H__

#include <gtk/gtk.h>

#define SUPER_FILES_TYPE_TOOLBAR super_files_toolbar_get_type()
#define SUPER_FILES_TOOLBAR(obj) \
	(G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_TOOLBAR, SuperFilesToolbar))
#define SUPER_FILES_TOOLBAR_CLASS(klass) \
	(G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_TOOLBAR, SuperFilesToolbarClass))
#define SUPER_FILES_IS_TOOLBAR(obj) \
	(G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_TOOLBAR))
#define SUPER_FILES_IS_TOOLBAR_CLASS(klass) \
	(G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_TOOLBAR))
#define SUPER_FILES_TOOLBAR_GET_CLASS(obj) \
	(G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_TOOLBAR, SuperFilesToolbarClass))

typedef struct _SuperFilesToolbar SuperFilesToolbar;
typedef struct _SuperFilesToolbarPriv SuperFilesToolbarPriv;
typedef struct _SuperFilesToolbarClass SuperFilesToolbarClass;

typedef enum {
	SUPER_FILES_TOOLBAR_MODE_PATH_BAR,
	SUPER_FILES_TOOLBAR_MODE_LOCATION_BAR,
} SuperFilesToolbarMode;

struct _SuperFilesToolbar {
	GtkBox parent;

	/* private */
	SuperFilesToolbarPriv *priv;
};

struct _SuperFilesToolbarClass {
	GtkBoxClass parent_class;
};

GType super_files_toolbar_get_type (void);

GtkWidget *super_files_toolbar_new (GtkActionGroup *action_group);

gboolean  super_files_toolbar_get_show_location_entry (SuperFilesToolbar *self);
GtkWidget *super_files_toolbar_get_path_bar (SuperFilesToolbar *self);
GtkWidget *super_files_toolbar_get_location_bar (SuperFilesToolbar *self);

void super_files_toolbar_set_show_main_bar (SuperFilesToolbar *self,
					 gboolean show_main_bar);
void super_files_toolbar_set_show_location_entry (SuperFilesToolbar *self,
					       gboolean show_location_entry);
void super_files_toolbar_update_for_location (SuperFilesToolbar *self);
#endif /* __SUPER_FILES_TOOLBAR_H__ */
