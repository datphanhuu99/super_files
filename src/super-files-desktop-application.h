/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * super-files-application: main Super Files application class.
 *
 * Copyright (C) 2000 Red Hat, Inc.
 * Copyright (C) 2010 Cosimo Cecchi <cosimoc@gnome.org>
 *
 * Super Files is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * Super Files is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 */

#ifndef __SUPER_FILES_DESKTOP_APPLICATION_H__
#define __SUPER_FILES_DESKTOP_APPLICATION_H__

#include <gdk/gdk.h>
#include <gio/gio.h>
#include <gtk/gtk.h>

#include <libsuper-files-private/super-files-undo-manager.h>

#include "super-files-window.h"
#include "super-files-application.h"

#define SUPER_FILES_TYPE_DESKTOP_APPLICATION super_files_desktop_application_get_type()
#define SUPER_FILES_DESKTOP_APPLICATION(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_DESKTOP_APPLICATION, SuperFilesDesktopApplication))
#define SUPER_FILES_DESKTOP_APPLICATION_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_DESKTOP_APPLICATION, SuperFilesDesktopApplicationClass))
#define SUPER_FILES_IS_DESKTOP_APPLICATION(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_DESKTOP_APPLICATION))
#define SUPER_FILES_IS_DESKTOP_APPLICATION_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_DESKTOP_APPLICATION))
#define SUPER_FILES_DESKTOP_APPLICATION_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_DESKTOP_APPLICATION, SuperFilesDesktopApplicationClass))

typedef struct _SuperFilesDesktopApplicationPriv SuperFilesDesktopApplicationPriv;

typedef struct {
	SuperFilesApplication parent;

	SuperFilesDesktopApplicationPriv *priv;
} SuperFilesDesktopApplication;

typedef struct {
	SuperFilesApplicationClass parent_class;
} SuperFilesDesktopApplicationClass;

GType super_files_desktop_application_get_type (void);

SuperFilesApplication *super_files_desktop_application_get_singleton (void);

#endif /* __SUPER_FILES_DESKTOP_APPLICATION_H__ */
