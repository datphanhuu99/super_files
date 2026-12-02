/* -*- Mode: C; indent-tabs-mode: nil; c-basic-offset: 4; tab-width: 4 -*- */

/*
 * super-files-preview-details.h - Widget for displaying file details in preview pane
 *
 * Copyright (C) 2026 Linux Mint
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

#ifndef SUPER_FILES_PREVIEW_DETAILS_H
#define SUPER_FILES_PREVIEW_DETAILS_H

#include <gtk/gtk.h>
#include "super-files-file.h"
#include "super-files-preview-info.h"

#define SUPER_FILES_TYPE_PREVIEW_DETAILS (super_files_preview_details_get_type())

G_DECLARE_FINAL_TYPE (SuperFilesPreviewDetails, super_files_preview_details, SUPER_FILES, PREVIEW_DETAILS, GtkBox)
GtkWidget *super_files_preview_details_new      (void);

void       super_files_preview_details_set_file (SuperFilesPreviewDetails *widget,
                                          SuperFilesFile           *file);
void       super_files_preview_details_refresh  (SuperFilesPreviewDetails *widget);
void       super_files_preview_details_set_info (SuperFilesPreviewDetails    *widget,
                                          const SuperFilesPreviewInfo *info);
void       super_files_preview_details_set_row  (SuperFilesPreviewDetails    *widget,
                                          SuperFilesPreviewRow         row,
                                          const gchar           *value);

#endif /* SUPER_FILES_PREVIEW_DETAILS_H */
