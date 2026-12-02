/* -*- Mode: C; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * Copyright (C) 2008 Red Hat, Inc.
 * Copyright (C) 2006 Paolo Borelli <pborelli@katamail.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street - Suite 500, Boston, MA 02110-1335, USA.
 *
 * Authors: David Zeuthen <davidz@redhat.com>
 *          Paolo Borelli <pborelli@katamail.com>
 *
 */

#ifndef __SUPER_FILES_X_CONTENT_BAR_H
#define __SUPER_FILES_X_CONTENT_BAR_H

#include <gtk/gtk.h>
#include <gio/gio.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_X_CONTENT_BAR         (super_files_x_content_bar_get_type ())
#define SUPER_FILES_X_CONTENT_BAR(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_X_CONTENT_BAR, SuperFilesXContentBar))
#define SUPER_FILES_X_CONTENT_BAR_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_X_CONTENT_BAR, SuperFilesXContentBarClass))
#define SUPER_FILES_IS_X_CONTENT_BAR(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_X_CONTENT_BAR))
#define SUPER_FILES_IS_X_CONTENT_BAR_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_X_CONTENT_BAR))
#define SUPER_FILES_X_CONTENT_BAR_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_X_CONTENT_BAR, SuperFilesXContentBarClass))

typedef struct SuperFilesXContentBarPrivate SuperFilesXContentBarPrivate;

typedef struct
{
	GtkInfoBar parent;

	SuperFilesXContentBarPrivate *priv;
} SuperFilesXContentBar;

typedef struct
{
	GtkInfoBarClass parent_class;
} SuperFilesXContentBarClass;

GType		 super_files_x_content_bar_get_type	(void) G_GNUC_CONST;

GtkWidget	*super_files_x_content_bar_new		   (GMount              *mount,
							    const char          *x_content_type);

G_END_DECLS

#endif /* __SUPER_FILES_X_CONTENT_BAR_H */
