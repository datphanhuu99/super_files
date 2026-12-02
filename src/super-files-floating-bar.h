/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* Super Files - Floating status bar.
 *
 * Copyright (C) 2011 Red Hat Inc.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Authors: Cosimo Cecchi <cosimoc@redhat.com>
 *
 */

#ifndef __SUPER_FILES_FLOATING_BAR_H__
#define __SUPER_FILES_FLOATING_BAR_H__

#include <gtk/gtk.h>

#define SUPER_FILES_FLOATING_BAR_ACTION_ID_STOP 1

#define SUPER_FILES_TYPE_FLOATING_BAR super_files_floating_bar_get_type()
#define SUPER_FILES_FLOATING_BAR(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_FLOATING_BAR, SuperFilesFloatingBar))
#define SUPER_FILES_FLOATING_BAR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_FLOATING_BAR, SuperFilesFloatingBarClass))
#define SUPER_FILES_IS_FLOATING_BAR(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_FLOATING_BAR))
#define SUPER_FILES_IS_FLOATING_BAR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_FLOATING_BAR))
#define SUPER_FILES_FLOATING_BAR_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_FLOATING_BAR, SuperFilesFloatingBarClass))

typedef struct _SuperFilesFloatingBar SuperFilesFloatingBar;
typedef struct _SuperFilesFloatingBarClass SuperFilesFloatingBarClass;
typedef struct _SuperFilesFloatingBarDetails SuperFilesFloatingBarDetails;

struct _SuperFilesFloatingBar {
	GtkBox parent;
	SuperFilesFloatingBarDetails *priv;
};

struct _SuperFilesFloatingBarClass {
	GtkBoxClass parent_class;
};

/* GObject */
GType       super_files_floating_bar_get_type  (void);

GtkWidget * super_files_floating_bar_new              (const gchar *label,
						    gboolean show_spinner);

void        super_files_floating_bar_set_label        (SuperFilesFloatingBar *self,
						    const gchar *label);
void        super_files_floating_bar_set_show_spinner (SuperFilesFloatingBar *self,
						    gboolean show_spinner);

void        super_files_floating_bar_add_action       (SuperFilesFloatingBar *self,
						    const gchar *stock_id,
						    gint action_id);
void        super_files_floating_bar_cleanup_actions  (SuperFilesFloatingBar *self);

#endif /* __SUPER_FILES_FLOATING_BAR_H__ */

