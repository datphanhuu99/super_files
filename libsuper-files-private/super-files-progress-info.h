/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-progress-info.h: file operation progress info.
 
   Copyright (C) 2007 Red Hat, Inc.
  
   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2 of the
   License, or (at your option) any later version.
  
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   General Public License for more details.
  
   You should have received a copy of the GNU General Public
   License along with this program; if not, write to the
   Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
   Boston, MA 02110-1335, USA.
  
   Author: Alexander Larsson <alexl@redhat.com>
*/

#ifndef SUPER_FILES_PROGRESS_INFO_H
#define SUPER_FILES_PROGRESS_INFO_H

#include <glib-object.h>
#include <gio/gio.h>

#define SUPER_FILES_TYPE_PROGRESS_INFO         (super_files_progress_info_get_type ())
#define SUPER_FILES_PROGRESS_INFO(o)           (G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_PROGRESS_INFO, SuperFilesProgressInfo))
#define SUPER_FILES_PROGRESS_INFO_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_PROGRESS_INFO, SuperFilesProgressInfoClass))
#define SUPER_FILES_IS_PROGRESS_INFO(o)        (G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_PROGRESS_INFO))
#define SUPER_FILES_IS_PROGRESS_INFO_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_PROGRESS_INFO))
#define SUPER_FILES_PROGRESS_INFO_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_PROGRESS_INFO, SuperFilesProgressInfoClass))

typedef struct _SuperFilesProgressInfo      SuperFilesProgressInfo;
typedef struct _SuperFilesProgressInfoClass SuperFilesProgressInfoClass;

GType super_files_progress_info_get_type (void) G_GNUC_CONST;

/* Signals:
   "changed" - status or details changed
   "progress-changed" - the percentage progress changed (or we pulsed if in activity_mode
   "started" - emited on job start
   "finished" - emitted when job is done
   
   All signals are emitted from idles in main loop.
   All methods are threadsafe.
 */

SuperFilesProgressInfo *super_files_progress_info_new (void);

GList *       super_files_get_all_progress_info (void);

char *        super_files_progress_info_get_status      (SuperFilesProgressInfo *info);
char *        super_files_progress_info_get_details     (SuperFilesProgressInfo *info);
char *        super_files_progress_info_get_initial_details (SuperFilesProgressInfo *info);
double        super_files_progress_info_get_progress    (SuperFilesProgressInfo *info);
GCancellable *super_files_progress_info_get_cancellable (SuperFilesProgressInfo *info);
void          super_files_progress_info_cancel          (SuperFilesProgressInfo *info);
gboolean      super_files_progress_info_get_is_started  (SuperFilesProgressInfo *info);
gboolean      super_files_progress_info_get_is_finished (SuperFilesProgressInfo *info);
gboolean      super_files_progress_info_get_is_paused   (SuperFilesProgressInfo *info);

void          super_files_progress_info_queue           (SuperFilesProgressInfo *info);
void          super_files_progress_info_start           (SuperFilesProgressInfo *info);
void          super_files_progress_info_finish          (SuperFilesProgressInfo *info);
void          super_files_progress_info_pause           (SuperFilesProgressInfo *info);
void          super_files_progress_info_resume          (SuperFilesProgressInfo *info);
void          super_files_progress_info_set_status      (SuperFilesProgressInfo *info,
						      const char           *status);
void          super_files_progress_info_take_status     (SuperFilesProgressInfo *info,
						      char                 *status);
void          super_files_progress_info_set_details     (SuperFilesProgressInfo *info,
						      const char           *details);
void          super_files_progress_info_take_initial_details (SuperFilesProgressInfo *info,
                              char                 *initial_details);
void          super_files_progress_info_take_details    (SuperFilesProgressInfo *info,
						      char                 *details);
void          super_files_progress_info_set_progress    (SuperFilesProgressInfo *info,
						      double                current,
						      double                total);
void          super_files_progress_info_pulse_progress  (SuperFilesProgressInfo *info);

gdouble       super_files_progress_info_get_elapsed_time (SuperFilesProgressInfo *info);


#endif /* SUPER_FILES_PROGRESS_INFO_H */
