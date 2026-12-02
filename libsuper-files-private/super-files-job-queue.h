/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/*
   super-files-job-queue.h - file operation queue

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
*/

#ifndef __SUPER_FILES_JOB_QUEUE_H__
#define __SUPER_FILES_JOB_QUEUE_H__

#include <glib-object.h>

#include <libsuper-files-private/super-files-progress-info.h>

#define SUPER_FILES_TYPE_JOB_QUEUE super_files_job_queue_get_type()
#define SUPER_FILES_JOB_QUEUE(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_JOB_QUEUE, SuperFilesJobQueue))
#define SUPER_FILES_JOB_QUEUE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_JOB_QUEUE, SuperFilesJobQueueClass))
#define SUPER_FILES_IS_JOB_QUEUE(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_JOB_QUEUE))
#define SUPER_FILES_IS_JOB_QUEUE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_JOB_QUEUE))
#define SUPER_FILES_JOB_QUEUE_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_JOB_QUEUE, SuperFilesJobQueueClass))

typedef struct _SuperFilesJobQueue SuperFilesJobQueue;
typedef struct _SuperFilesJobQueueClass SuperFilesJobQueueClass;
typedef struct _SuperFilesJobQueuePriv SuperFilesJobQueuePriv;

struct _SuperFilesJobQueue {
  GObject parent;

  /* private */
  SuperFilesJobQueuePriv *priv;
};

struct _SuperFilesJobQueueClass {
  GObjectClass parent_class;
};

GType super_files_job_queue_get_type (void);

SuperFilesJobQueue *super_files_job_queue_get (void);

void super_files_job_queue_add_new_job (SuperFilesJobQueue *self,
                                 GIOSchedulerJobFunc job_func,
                                 gpointer user_data,
                                 GCancellable *cancellable,
                                 SuperFilesProgressInfo *info,
                                 gboolean start_immediately);

void super_files_job_queue_start_next_job (SuperFilesJobQueue *self);

void super_files_job_queue_start_job_by_info (SuperFilesJobQueue     *self,
                                       SuperFilesProgressInfo *info);

GList *super_files_job_queue_get_all_jobs (SuperFilesJobQueue *self);

G_END_DECLS

#endif /* __SUPER_FILES_JOB_QUEUE_H__ */
