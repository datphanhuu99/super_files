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

#ifndef __SUPER_FILES_PREVIEWER_H__
#define __SUPER_FILES_PREVIEWER_H__

#include <gio/gio.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_PREVIEWER super_files_previewer_get_type()
#define SUPER_FILES_PREVIEWER(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_PREVIEWER, SuperFilesPreviewer))
#define SUPER_FILES_PREVIEWER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_PREVIEWER, SuperFilesPreviewerClass))
#define SUPER_FILES_IS_PREVIEWER(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_PREVIEWER))
#define SUPER_FILES_IS_PREVIEWER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_PREVIEWER))
#define SUPER_FILES_PREVIEWER_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_PREVIEWER, SuperFilesPreviewerClass))

typedef struct _SuperFilesPreviewerPriv SuperFilesPreviewerPriv;

typedef struct {
  GObject parent;

  /* private */
  SuperFilesPreviewerPriv *priv;
} SuperFilesPreviewer;

typedef struct {
  GObjectClass parent_class;
} SuperFilesPreviewerClass;

GType super_files_previewer_get_type (void);

SuperFilesPreviewer *super_files_previewer_get_singleton (void);
void super_files_previewer_call_show_file (SuperFilesPreviewer       *previewer,
                                    const gchar         *uri,
                                    guint                xid,
                                    gboolean             close_if_already_visible,
                                    GAsyncReadyCallback  callback,
                                    gpointer             user_data);
gboolean super_files_previewer_call_show_file_finish (GAsyncResult  *result,
                                               GError       **error);
void super_files_previewer_call_close (SuperFilesPreviewer *previewer);

G_END_DECLS

#endif /* __SUPER_FILES_PREVIEWER_H__ */
