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

#include <config.h>
#include <math.h>
#include <glib/gi18n.h>
#include <eel/eel-string.h>
#include <eel/eel-glib-extensions.h>
#include "super-files-progress-info.h"
#include "super-files-progress-info-manager.h"

enum {
  CHANGED,
  QUEUED,
  PROGRESS_CHANGED,
  STARTED,
  FINISHED,
  LAST_SIGNAL
};

#define SIGNAL_DELAY_MSEC 100

static guint signals[LAST_SIGNAL] = { 0 };

struct _SuperFilesProgressInfo
{
	GObject parent_instance;
	
	GCancellable *cancellable;
    GCond cond;
    GMutex info_lock;
    GTimer *time;

	char *status;
	char *details;
    char *initial_details;
	double progress;
	gboolean activity_mode;
	gboolean started;
	gboolean finished;
	gboolean paused;
    gboolean queued;
	
	GSource *idle_source;
	gboolean source_is_now;
	
	gboolean start_at_idle;
	gboolean finish_at_idle;
	gboolean changed_at_idle;
	gboolean progress_at_idle;
    gboolean queue_at_idle;
};

struct _SuperFilesProgressInfoClass
{
	GObjectClass parent_class;
};

G_DEFINE_TYPE (SuperFilesProgressInfo, super_files_progress_info, G_TYPE_OBJECT)

static void
super_files_progress_info_finalize (GObject *object)
{
	SuperFilesProgressInfo *info;
	
	info = SUPER_FILES_PROGRESS_INFO (object);

	g_free (info->status);
	g_free (info->details);
    g_free (info->initial_details);
	g_object_unref (info->cancellable);
    g_timer_destroy (info->time);
    g_cond_clear (&info->cond);
    g_mutex_clear (&info->info_lock);
	
	if (G_OBJECT_CLASS (super_files_progress_info_parent_class)->finalize) {
		(*G_OBJECT_CLASS (super_files_progress_info_parent_class)->finalize) (object);
	}
}

static void
super_files_progress_info_dispose (GObject *object)
{
	SuperFilesProgressInfo *info;
	
	info = SUPER_FILES_PROGRESS_INFO (object);

	g_mutex_lock (&info->info_lock);

	/* Destroy source in dispose, because the callback
	   could come here before the destroy, which should
	   ressurect the object for a while */
	if (info->idle_source) {
		g_source_destroy (info->idle_source);
		g_source_unref (info->idle_source);
		info->idle_source = NULL;
	}
	g_mutex_unlock (&info->info_lock);
}

static void
super_files_progress_info_class_init (SuperFilesProgressInfoClass *klass)
{
	GObjectClass *gobject_class = G_OBJECT_CLASS (klass);
	
	gobject_class->finalize = super_files_progress_info_finalize;
	gobject_class->dispose = super_files_progress_info_dispose;
	
	signals[CHANGED] =
		g_signal_new ("changed",
			      SUPER_FILES_TYPE_PROGRESS_INFO,
			      G_SIGNAL_RUN_LAST,
			      0,
			      NULL, NULL,
			      g_cclosure_marshal_VOID__VOID,
			      G_TYPE_NONE, 0);
	
    signals[QUEUED] =
        g_signal_new ("queued",
                  SUPER_FILES_TYPE_PROGRESS_INFO,
                  G_SIGNAL_RUN_LAST,
                  0,
                  NULL, NULL,
                  g_cclosure_marshal_VOID__VOID,
                  G_TYPE_NONE, 0);

	signals[PROGRESS_CHANGED] =
		g_signal_new ("progress-changed",
			      SUPER_FILES_TYPE_PROGRESS_INFO,
			      G_SIGNAL_RUN_LAST,
			      0,
			      NULL, NULL,
			      g_cclosure_marshal_VOID__VOID,
			      G_TYPE_NONE, 0);
	
	signals[STARTED] =
		g_signal_new ("started",
			      SUPER_FILES_TYPE_PROGRESS_INFO,
			      G_SIGNAL_RUN_LAST,
			      0,
			      NULL, NULL,
			      g_cclosure_marshal_VOID__VOID,
			      G_TYPE_NONE, 0);
	
	signals[FINISHED] =
		g_signal_new ("finished",
			      SUPER_FILES_TYPE_PROGRESS_INFO,
			      G_SIGNAL_RUN_LAST,
			      0,
			      NULL, NULL,
			      g_cclosure_marshal_VOID__VOID,
			      G_TYPE_NONE, 0);
	
}

static void
super_files_progress_info_init (SuperFilesProgressInfo *info)
{
	SuperFilesProgressInfoManager *manager;

	info->cancellable = g_cancellable_new ();
    g_cond_init (&info->cond);
    info->time = g_timer_new ();
    g_mutex_init (&info->info_lock);

	manager = super_files_progress_info_manager_new ();
	super_files_progress_info_manager_add_new_info (manager, info);
	g_object_unref (manager);
}

SuperFilesProgressInfo *
super_files_progress_info_new (void)
{
	SuperFilesProgressInfo *info;
	
	info = g_object_new (SUPER_FILES_TYPE_PROGRESS_INFO, NULL);
	
	return info;
}

char *
super_files_progress_info_get_status (SuperFilesProgressInfo *info)
{
	char *res;
	
	g_mutex_lock (&info->info_lock);
	
	if (info->status) {
		res = g_strdup (info->status);
	} else {
		res = g_strdup (_("Preparing"));
	}
	
	g_mutex_unlock (&info->info_lock);
	
	return res;
}

char *
super_files_progress_info_get_details (SuperFilesProgressInfo *info)
{
	char *res;
	
	g_mutex_lock (&info->info_lock);
	
	if (info->details) {
		res = g_strdup (info->details);
	} else {
		res = g_strdup (_("Preparing"));
	}
	
	g_mutex_unlock (&info->info_lock);

	return res;
}

char *
super_files_progress_info_get_initial_details (SuperFilesProgressInfo *info)
{
    char *res;
    
    g_mutex_lock (&info->info_lock);
    
    if (info->initial_details) {
        res = g_strdup (info->initial_details);
    } else {
        res = g_strdup (_("Preparing"));
    }
    
    g_mutex_unlock (&info->info_lock);

    return res;
}

double
super_files_progress_info_get_progress (SuperFilesProgressInfo *info)
{
	double res;
	
	g_mutex_lock (&info->info_lock);

	if (info->activity_mode) {
		res = -1.0;
	} else {
		res = info->progress;
	}
	
	g_mutex_unlock (&info->info_lock);
	
	return res;
}

void
super_files_progress_info_cancel (SuperFilesProgressInfo *info)
{
	g_mutex_lock (&info->info_lock);
	
	g_cancellable_cancel (info->cancellable);

    info->paused = FALSE;
    g_cond_signal (&info->cond);

	g_mutex_unlock (&info->info_lock);
}

GCancellable *
super_files_progress_info_get_cancellable (SuperFilesProgressInfo *info)
{
	GCancellable *c;
	
	g_mutex_lock (&info->info_lock);
	
	c = g_object_ref (info->cancellable);
	
	g_mutex_unlock (&info->info_lock);
	
	return c;
}

gboolean
super_files_progress_info_get_is_started (SuperFilesProgressInfo *info)
{
	gboolean res;
	
	g_mutex_lock (&info->info_lock);
	
	res = info->started;
	
	g_mutex_unlock (&info->info_lock);
	
	return res;
}

gboolean
super_files_progress_info_get_is_finished (SuperFilesProgressInfo *info)
{
	gboolean res;
	
	g_mutex_lock (&info->info_lock);
	
	res = info->finished;
	
	g_mutex_unlock (&info->info_lock);
	
	return res;
}

gboolean
super_files_progress_info_get_is_paused (SuperFilesProgressInfo *info)
{
	gboolean res;
	
	g_mutex_lock (&info->info_lock);
	
	res = info->paused;
	
	g_mutex_unlock (&info->info_lock);
	
	return res;
}

static gboolean
idle_callback (gpointer data)
{
	SuperFilesProgressInfo *info = data;
	gboolean start_at_idle;
	gboolean finish_at_idle;
	gboolean changed_at_idle;
	gboolean progress_at_idle;
    gboolean queue_at_idle;
	GSource *source;

	source = g_main_current_source ();
	
	g_mutex_lock (&info->info_lock);

	/* Protect agains races where the source has
	   been destroyed on another thread while it
	   was being dispatched.
	   Similar to what gdk_threads_add_idle does.
	*/
	if (g_source_is_destroyed (source)) {
		g_mutex_unlock (&info->info_lock);
		return FALSE;
	}

	/* We hadn't destroyed the source, so take a ref.
	 * This might ressurect the object from dispose, but
	 * that should be ok.
	 */
	g_object_ref (info);

	g_assert (source == info->idle_source);
	
	g_source_unref (source);
	info->idle_source = NULL;
	
	start_at_idle = info->start_at_idle;
	finish_at_idle = info->finish_at_idle;
	changed_at_idle = info->changed_at_idle;
	progress_at_idle = info->progress_at_idle;
    queue_at_idle = info->queue_at_idle;
	
	info->start_at_idle = FALSE;
	info->finish_at_idle = FALSE;
	info->changed_at_idle = FALSE;
	info->progress_at_idle = FALSE;
    info->queue_at_idle = FALSE;
	
	g_mutex_unlock (&info->info_lock);

    if (queue_at_idle) {
        g_signal_emit (info,
                   signals[QUEUED],
                   0);
    }

	if (start_at_idle) {
		g_signal_emit (info,
			       signals[STARTED],
			       0);
	}
	
	if (changed_at_idle) {
		g_signal_emit (info,
			       signals[CHANGED],
			       0);
	}
	
	if (progress_at_idle) {
		g_signal_emit (info,
			       signals[PROGRESS_CHANGED],
			       0);
	}
	
	if (finish_at_idle) {
		g_signal_emit (info,
			       signals[FINISHED],
			       0);
	}

	g_object_unref (info);
	
	return FALSE;
}

/* Called with lock held */
static void
queue_idle (SuperFilesProgressInfo *info, gboolean now)
{
	if (info->idle_source == NULL ||
	    (now && !info->source_is_now)) {
		if (info->idle_source) {
			g_source_destroy (info->idle_source);
			g_source_unref (info->idle_source);
			info->idle_source = NULL;
		}
		
		info->source_is_now = now;
		if (now) {
			info->idle_source = g_idle_source_new ();
		} else {
			info->idle_source = g_timeout_source_new (SIGNAL_DELAY_MSEC);
		}
		g_source_set_callback (info->idle_source, idle_callback, info, NULL);
		g_source_attach (info->idle_source, NULL);
	}
}

void
super_files_progress_info_queue (SuperFilesProgressInfo *info)
{
    g_mutex_lock (&info->info_lock);
    
    if (!info->queued) {
        info->queued = TRUE;
        
        info->queue_at_idle = TRUE;
        queue_idle (info, TRUE);
    }
    
    g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_pause (SuperFilesProgressInfo *info)
{
	g_mutex_lock (&info->info_lock);

	if (!info->paused) {
		info->paused = TRUE;
        g_timer_stop (info->time);
	}

	g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_resume (SuperFilesProgressInfo *info)
{
	g_mutex_lock (&info->info_lock);

	if (info->paused) {
		info->paused = FALSE;
        if (!g_timer_is_active (info->time)) {
            g_timer_continue (info->time);
        }
	}

    g_cond_signal (&info->cond);

	g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_start (SuperFilesProgressInfo *info)
{
	g_mutex_lock (&info->info_lock);
	
	if (!info->started) {
		info->started = TRUE;
		
		info->start_at_idle = TRUE;
		queue_idle (info, TRUE);
	}

    g_timer_start (info->time);

	g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_finish (SuperFilesProgressInfo *info)
{
	g_mutex_lock (&info->info_lock);
	
	if (!info->finished) {
		info->finished = TRUE;
		
		info->finish_at_idle = TRUE;
		queue_idle (info, TRUE);
	}
	
	g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_take_status (SuperFilesProgressInfo *info,
				    char *status)
{
	g_mutex_lock (&info->info_lock);
	
	if (g_strcmp0 (info->status, status) != 0) {
		g_free (info->status);
		info->status = status;
		
		info->changed_at_idle = TRUE;
		queue_idle (info, FALSE);
	} else {
		g_free (status);
	}
	
	g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_set_status (SuperFilesProgressInfo *info,
				   const char *status)
{
	g_mutex_lock (&info->info_lock);
	
	if (g_strcmp0 (info->status, status) != 0) {
		g_free (info->status);
		info->status = g_strdup (status);
		
		info->changed_at_idle = TRUE;
		queue_idle (info, FALSE);
	}
	
	g_mutex_unlock (&info->info_lock);
}


void
super_files_progress_info_take_details (SuperFilesProgressInfo *info,
				     char           *details)
{
	g_mutex_lock (&info->info_lock);
	
	if (g_strcmp0 (info->details, details) != 0) {
		g_free (info->details);
		info->details = details;
		
		info->changed_at_idle = TRUE;
		queue_idle (info, FALSE);
	} else {
		g_free (details);
	}
  
	g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_set_details (SuperFilesProgressInfo *info,
				    const char           *details)
{
	g_mutex_lock (&info->info_lock);
	
	if (g_strcmp0 (info->details, details) != 0) {
		g_free (info->details);
		info->details = g_strdup (details);
		
		info->changed_at_idle = TRUE;
		queue_idle (info, FALSE);
	}
  
	g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_take_initial_details (SuperFilesProgressInfo *info,
                                                     char *initial_details)
{
    g_mutex_lock (&info->info_lock);
    
    if (g_strcmp0 (info->initial_details, initial_details) != 0) {
        g_free (info->initial_details);
        info->initial_details = initial_details;
        
        info->changed_at_idle = TRUE;
        queue_idle (info, FALSE);
    } else {
        g_free (initial_details);
    }
  
    g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_pulse_progress (SuperFilesProgressInfo *info)
{
	g_mutex_lock (&info->info_lock);

	info->activity_mode = TRUE;
	info->progress = 0.0;
	info->progress_at_idle = TRUE;
	queue_idle (info, FALSE);
	

    while (info->paused) {
        g_cond_wait (&info->cond, &info->info_lock);
    }

	g_mutex_unlock (&info->info_lock);
}

void
super_files_progress_info_set_progress (SuperFilesProgressInfo *info,
				     double                current,
				     double                total)
{
	double current_percent;
	
	if (total <= 0) {
		current_percent = 1.0;
	} else {
		current_percent = current / total;

		if (current_percent < 0) {
			current_percent	= 0;
		}
		
		if (current_percent > 1.0) {
			current_percent	= 1.0;
		}
	}
	
	g_mutex_lock (&info->info_lock);
	
	if (info->activity_mode || /* emit on switch from activity mode */
	    fabs (current_percent - info->progress) > 0
	    ) {
		info->activity_mode = FALSE;
		info->progress = current_percent;
		info->progress_at_idle = TRUE;
		queue_idle (info, FALSE);
	}

    while (info->paused) {
        g_cond_wait (&info->cond, &info->info_lock);
    }

	g_mutex_unlock (&info->info_lock);

}

gdouble
super_files_progress_info_get_elapsed_time (SuperFilesProgressInfo *info)
{
    gdouble elapsed;

    g_mutex_lock (&info->info_lock);
    elapsed = g_timer_elapsed (info->time, NULL);
    g_mutex_unlock (&info->info_lock);

    return elapsed;
}