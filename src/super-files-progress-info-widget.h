/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * super-files-progress-info-widget.h: file operation progress user interface.
 *
 * Copyright (C) 2007, 2011 Red Hat, Inc.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Authors: Alexander Larsson <alexl@redhat.com>
 *          Cosimo Cecchi <cosimoc@redhat.com>
 *
 */

#ifndef __SUPER_FILES_PROGRESS_INFO_WIDGET_H__
#define __SUPER_FILES_PROGRESS_INFO_WIDGET_H__

#include <gtk/gtk.h>

#include <libsuper-files-private/super-files-progress-info.h>

#define SUPER_FILES_TYPE_PROGRESS_INFO_WIDGET super_files_progress_info_widget_get_type()
#define SUPER_FILES_PROGRESS_INFO_WIDGET(obj) \
	(G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_PROGRESS_INFO_WIDGET, SuperFilesProgressInfoWidget))
#define SUPER_FILES_PROGRESS_INFO_WIDGET_CLASS(klass) \
	(G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_PROGRESS_INFO_WIDGET, SuperFilesProgressInfoWidgetClass))
#define SUPER_FILES_IS_PROGRESS_INFO_WIDGET(obj) \
	(G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_PROGRESS_INFO_WIDGET))
#define SUPER_FILES_IS_PROGRESS_INFO_WIDGET_CLASS(klass) \
	(G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_PROGRESS_INFO_WIDGET))
#define SUPER_FILES_PROGRESS_INFO_WIDGET_GET_CLASS(obj) \
	(G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_PROGRESS_INFO_WIDGET, SuperFilesProgressInfoWidgetClass))

typedef struct _SuperFilesProgressInfoWidgetPriv SuperFilesProgressInfoWidgetPriv;

typedef struct {
	GtkBox parent;

	/* private */
	SuperFilesProgressInfoWidgetPriv *priv;
} SuperFilesProgressInfoWidget;

typedef struct {
	GtkBoxClass parent_class;
} SuperFilesProgressInfoWidgetClass;

struct _SuperFilesProgressInfoWidgetPriv {
    SuperFilesProgressInfo *info;

    GtkWidget *stack;
    GtkWidget *separator;

    /* pre-start page */
    GtkWidget *pre_info; /* GtkLabel */

    GtkWidget *pending_start_pause_button;
    GtkWidget *running_start_pause_button;

    GtkWidget *status; /* GtkLabel */
    GtkWidget *details; /* GtkLabel */
    GtkWidget *progress_bar;
};

GType super_files_progress_info_widget_get_type (void);

GtkWidget * super_files_progress_info_widget_new (SuperFilesProgressInfo *info);

#endif /* __SUPER_FILES_PROGRESS_INFO_WIDGET_H__ */
