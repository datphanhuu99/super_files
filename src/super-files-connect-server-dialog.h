/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * Super Files
 *
 * Copyright (C) 2003 Red Hat, Inc.
 * Copyright (C) 2010 Cosimo Cecchi <cosimoc@gnome.org>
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
 * You should have received a copy of the GNU General Public
 * License along with this program; see the file COPYING.  If not,
 * write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 */

#ifndef SUPER_FILES_CONNECT_SERVER_DIALOG_H
#define SUPER_FILES_CONNECT_SERVER_DIALOG_H

#include <gio/gio.h>
#include <gtk/gtk.h>

#include "super-files-application.h"
#include "super-files-window.h"

#define SUPER_FILES_TYPE_CONNECT_SERVER_DIALOG\
	(super_files_connect_server_dialog_get_type ())
#define SUPER_FILES_CONNECT_SERVER_DIALOG(obj)\
        (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_CONNECT_SERVER_DIALOG,\
				     SuperFilesConnectServerDialog))
#define SUPER_FILES_CONNECT_SERVER_DIALOG_CLASS(klass)\
	(G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_CONNECT_SERVER_DIALOG,\
				  SuperFilesConnectServerDialogClass))
#define SUPER_FILES_IS_CONNECT_SERVER_DIALOG(obj)\
	(G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_CONNECT_SERVER_DIALOG)

typedef struct _SuperFilesConnectServerDialog SuperFilesConnectServerDialog;
typedef struct _SuperFilesConnectServerDialogClass SuperFilesConnectServerDialogClass;
typedef struct _SuperFilesConnectServerDialogDetails SuperFilesConnectServerDialogDetails;

struct _SuperFilesConnectServerDialog {
	GtkDialog parent;
	SuperFilesConnectServerDialogDetails *details;
};

struct _SuperFilesConnectServerDialogClass {
	GtkDialogClass parent_class;
};

GType super_files_connect_server_dialog_get_type (void);

GtkWidget* super_files_connect_server_dialog_new (SuperFilesWindow *window);

void super_files_connect_server_dialog_display_location_async (SuperFilesConnectServerDialog *self,
							    GFile *location,
							    GAsyncReadyCallback callback,
							    gpointer user_data);
gboolean super_files_connect_server_dialog_display_location_finish (SuperFilesConnectServerDialog *self,
								 GAsyncResult *result,
								 GError **error);

void super_files_connect_server_dialog_fill_details_async (SuperFilesConnectServerDialog *self,
							GMountOperation *operation,
							const gchar *default_user,
							const gchar *default_domain,
							GAskPasswordFlags flags,
							GAsyncReadyCallback callback,
							gpointer user_data);
gboolean super_files_connect_server_dialog_fill_details_finish (SuperFilesConnectServerDialog *self,
							     GAsyncResult *result);

#endif /* SUPER_FILES_CONNECT_SERVER_DIALOG_H */
