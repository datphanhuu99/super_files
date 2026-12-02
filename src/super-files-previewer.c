/*
 * super-files-previewer: super-files previewer DBus wrapper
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

#include "super-files-previewer.h"

#define DEBUG_FLAG SUPER_FILES_DEBUG_PREVIEWER
#include <libsuper-files-private/super-files-debug.h>

#include <gio/gio.h>

G_DEFINE_TYPE (SuperFilesPreviewer, super_files_previewer, G_TYPE_OBJECT);

#define PREVIEWER_DBUS_NAME "org.superfiles.Preview"
#define PREVIEWER_DBUS_IFACE "org.superfiles.Preview"
#define PREVIEWER_DBUS_PATH "/org/superfiles/Preview"

static SuperFilesPreviewer *singleton = NULL;

struct _SuperFilesPreviewerPriv {
  GDBusConnection *connection;
};

static void
super_files_previewer_dispose (GObject *object)
{
  SuperFilesPreviewer *self = SUPER_FILES_PREVIEWER (object);

  DEBUG ("%p", self);

  g_clear_object (&self->priv->connection);

  G_OBJECT_CLASS (super_files_previewer_parent_class)->dispose (object);
}

static GObject *
super_files_previewer_constructor (GType type,
                                guint n_construct_params,
                                GObjectConstructParam *construct_params)
{
  GObject *retval;

  if (singleton != NULL)
    return G_OBJECT (singleton);

  retval = G_OBJECT_CLASS (super_files_previewer_parent_class)->constructor
    (type, n_construct_params, construct_params);

  singleton = SUPER_FILES_PREVIEWER (retval);
  g_object_add_weak_pointer (retval, (gpointer) &singleton);

  return retval;
}

static void
super_files_previewer_init (SuperFilesPreviewer *self)
{
  GError *error = NULL;

  self->priv = G_TYPE_INSTANCE_GET_PRIVATE (self, SUPER_FILES_TYPE_PREVIEWER,
                                            SuperFilesPreviewerPriv);

  self->priv->connection = g_bus_get_sync (G_BUS_TYPE_SESSION,
                                           NULL, &error);

  if (error != NULL) {
    g_printerr ("Unable to initialize DBus connection: %s", error->message);
    g_error_free (error);
    return;
  }
}

static void
super_files_previewer_class_init (SuperFilesPreviewerClass *klass)
{
  GObjectClass *oclass;

  oclass = G_OBJECT_CLASS (klass);
  oclass->constructor = super_files_previewer_constructor;
  oclass->dispose = super_files_previewer_dispose;

  g_type_class_add_private (klass, sizeof (SuperFilesPreviewerPriv));
}

static void
previewer_close_ready_cb (GObject *source,
                          GAsyncResult *res,
                          gpointer user_data)
{
  SuperFilesPreviewer *self = user_data;
  GError *error = NULL;

  g_dbus_connection_call_finish (self->priv->connection,
                                 res, &error);

  if (error != NULL) {
    DEBUG ("Unable to call Close on SuperFilesPreviewer: %s",
           error->message);
    g_error_free (error);
  }

  g_object_unref (self);
}

SuperFilesPreviewer *
super_files_previewer_get_singleton (void)
{
  return g_object_new (SUPER_FILES_TYPE_PREVIEWER, NULL);
}

void
super_files_previewer_call_show_file (SuperFilesPreviewer       *self,
                               const gchar         *uri,
                               guint                xid,
                               gboolean             close_if_already_visible,
                               GAsyncReadyCallback  callback,
                               gpointer             user_data)
{
  if (self->priv->connection == NULL) {
    g_task_report_new_error (self, callback, user_data,
                             super_files_previewer_call_show_file,
                             G_IO_ERROR, G_IO_ERROR_NOT_CONNECTED,
                             "No DBus connection available");
    return;
  }

  g_dbus_connection_call (self->priv->connection,
                          PREVIEWER_DBUS_NAME,
                          PREVIEWER_DBUS_PATH,
                          PREVIEWER_DBUS_IFACE,
                          "ShowFile",
                          g_variant_new ("(sib)",
                            uri, xid, close_if_already_visible),
                          NULL,
                          G_DBUS_CALL_FLAGS_NONE,
                          -1,
                          NULL,
                          callback,
                          user_data);
}

gboolean
super_files_previewer_call_show_file_finish (GAsyncResult  *result,
                                      GError       **error)
{
    GObject *connection;
    GVariant *reply;
    GError *local_error = NULL;

    if (g_async_result_is_tagged (result, super_files_previewer_call_show_file)) {
        g_task_propagate_boolean (G_TASK (result), &local_error);
    } else {
        connection = g_async_result_get_source_object (result);
        reply = g_dbus_connection_call_finish (G_DBUS_CONNECTION (connection), result, &local_error);
        g_object_unref (connection);

        if (reply != NULL) {
            g_variant_unref (reply);
        }
    }

    if (local_error != NULL) {
        DEBUG ("Unable to call ShowFile on SuperFilesPreviewer: %s", local_error->message);
        g_propagate_error (error, local_error);
        return FALSE;
    }

    return TRUE;
}

void
super_files_previewer_call_close (SuperFilesPreviewer *self)
{
  if (self->priv->connection == NULL) {
    g_printerr ("No DBus connection available");
    return;
  }

  /* don't autostart the previewer if it's not running */
  g_dbus_connection_call (self->priv->connection,
                          PREVIEWER_DBUS_NAME,
                          PREVIEWER_DBUS_PATH,
                          PREVIEWER_DBUS_IFACE,
                          "Close",
                          NULL,
                          NULL,
                          G_DBUS_CALL_FLAGS_NO_AUTO_START,
                          -1,
                          NULL,
                          previewer_close_ready_cb,
                          g_object_ref (self));
}
