/* -*- Mode: C; indent-tabs-mode: nil; c-basic-offset: 4; tab-width: 4 -*- */

/*
 * super-files-preview-pane.h - Container widget for preview pane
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

#ifndef SUPER_FILES_PREVIEW_PANE_H
#define SUPER_FILES_PREVIEW_PANE_H

#include <gtk/gtk.h>
#include <libsuper-files-private/super-files-file.h>

#define SUPER_FILES_TYPE_PREVIEW_PANE (super_files_preview_pane_get_type())

G_DECLARE_FINAL_TYPE (SuperFilesPreviewPane, super_files_preview_pane, SUPER_FILES, PREVIEW_PANE, GtkBox)
GtkWidget *super_files_preview_pane_new             (void);

void       super_files_preview_pane_set_selection   (SuperFilesPreviewPane *pane,
                                              GList           *selection);
gboolean   super_files_preview_pane_toggle_playback (SuperFilesPreviewPane *pane);

#endif /* SUPER_FILES_PREVIEW_PANE_H */
