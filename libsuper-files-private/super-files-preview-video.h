/* -*- Mode: C; indent-tabs-mode: nil; c-basic-offset: 4; tab-width: 4 -*- */

/*
 * super-files-preview-video.h - Video playback widget for the preview pane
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

#ifndef SUPER_FILES_PREVIEW_VIDEO_H
#define SUPER_FILES_PREVIEW_VIDEO_H

#include <gtk/gtk.h>
#include "super-files-file.h"
#include "super-files-preview-info.h"

#define SUPER_FILES_TYPE_PREVIEW_VIDEO (super_files_preview_video_get_type ())

G_DECLARE_FINAL_TYPE (SuperFilesPreviewVideo, super_files_preview_video, SUPER_FILES, PREVIEW_VIDEO, GtkBox)

gboolean   super_files_preview_video_available   (void);
GtkWidget *super_files_preview_video_new         (void);
void       super_files_preview_video_set_file    (SuperFilesPreviewVideo *video,
                                           SuperFilesFile         *file);
void       super_files_preview_video_set_info    (SuperFilesPreviewVideo      *video,
                                           const SuperFilesPreviewInfo *info);
void       super_files_preview_video_refresh     (SuperFilesPreviewVideo *video,
                                           gboolean          content_changed);
gboolean   super_files_preview_video_toggle_playback (SuperFilesPreviewVideo *video);

#endif /* SUPER_FILES_PREVIEW_VIDEO_H */
