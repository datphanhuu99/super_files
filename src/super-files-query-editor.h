/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * Copyright (C) 2005 Red Hat, Inc.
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
 *
 * Author: Alexander Larsson <alexl@redhat.com>
 *
 */

#ifndef SUPER_FILES_QUERY_EDITOR_H
#define SUPER_FILES_QUERY_EDITOR_H

#include <gtk/gtk.h>

#include <libsuper-files-private/super-files-query.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_QUERY_EDITOR (super_files_query_editor_get_type ())

G_DECLARE_FINAL_TYPE (SuperFilesQueryEditor, super_files_query_editor, SUPER_FILES, QUERY_EDITOR, GtkBox)

GtkWidget* super_files_query_editor_new                (void);

SuperFilesQuery   *super_files_query_editor_get_query          (SuperFilesQueryEditor *editor);
void         super_files_query_editor_set_query          (SuperFilesQueryEditor *editor,
                                                   SuperFilesQuery       *query);
GFile       *super_files_query_editor_get_location       (SuperFilesQueryEditor *editor);
void         super_files_query_editor_set_location       (SuperFilesQueryEditor *editor,
                                                   GFile           *location);
void         super_files_query_editor_set_active         (SuperFilesQueryEditor *editor,
                                                   gchar           *base_uri,
                                                   gboolean         active);
gboolean     super_files_query_editor_get_active         (SuperFilesQueryEditor *editor);
const gchar *super_files_query_editor_get_base_uri       (SuperFilesQueryEditor *editor);

G_END_DECLS

#endif /* SUPER_FILES_QUERY_EDITOR_H */
