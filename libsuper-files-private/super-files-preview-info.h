/* -*- Mode: C; indent-tabs-mode: nil; c-basic-offset: 4; tab-width: 4 -*- */

/*
 * super-files-preview-info.h - Probe results shown in the preview pane's details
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

#ifndef SUPER_FILES_PREVIEW_INFO_H
#define SUPER_FILES_PREVIEW_INFO_H

#include <glib.h>
#include <gdk-pixbuf/gdk-pixbuf.h>

/* Type-specific rows, shown in this order between Type and Modified */
typedef enum {
    SUPER_FILES_PREVIEW_ROW_TITLE,
    SUPER_FILES_PREVIEW_ROW_ARTIST,
    SUPER_FILES_PREVIEW_ROW_ALBUM,
    SUPER_FILES_PREVIEW_ROW_YEAR,
    SUPER_FILES_PREVIEW_ROW_TRACK,
    SUPER_FILES_PREVIEW_ROW_GENRE,
    SUPER_FILES_PREVIEW_ROW_DURATION,
    SUPER_FILES_PREVIEW_ROW_DIMENSIONS,
    SUPER_FILES_PREVIEW_ROW_FRAME_RATE,
    SUPER_FILES_PREVIEW_ROW_VIDEO_CODEC,
    SUPER_FILES_PREVIEW_ROW_AUDIO,
    SUPER_FILES_PREVIEW_ROW_FORMAT,
    SUPER_FILES_PREVIEW_ROW_MISSING_CODECS,
    SUPER_FILES_PREVIEW_ROW_DATE_TAKEN,
    SUPER_FILES_PREVIEW_ROW_CAMERA,
    SUPER_FILES_PREVIEW_ROW_EXPOSURE,
    SUPER_FILES_PREVIEW_N_ROWS
} SuperFilesPreviewRow;

typedef struct {
    gchar *rows[SUPER_FILES_PREVIEW_N_ROWS];   /* NULL rows are hidden */
    GdkPixbuf *cover;                   /* a grabbed video frame, media only */
    GBytes *cover_bytes;                /* encoded embedded art, media only, unset when cover is set */
    gint64 duration;                    /* nanoseconds, 0 when unknown, media only */
} SuperFilesPreviewInfo;

void   super_files_preview_info_free         (SuperFilesPreviewInfo *info);

gchar *super_files_preview_format_dimensions (gint       width,
                                       gint       height);
gchar *super_files_preview_format_time       (gint64     nanoseconds);
gchar *super_files_preview_join_parts        (GPtrArray *parts);   /* frees parts */
gchar *super_files_preview_take_stripped     (gchar     *value);   /* frees value if blank */

G_DEFINE_AUTOPTR_CLEANUP_FUNC (SuperFilesPreviewInfo, super_files_preview_info_free)

#endif /* SUPER_FILES_PREVIEW_INFO_H */
