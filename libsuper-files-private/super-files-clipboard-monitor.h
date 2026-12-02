/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-clipboard-monitor.h: lets you notice clipboard changes.
    
   Copyright (C) 2004 Red Hat, Inc.
  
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

#ifndef SUPER_FILES_CLIPBOARD_MONITOR_H
#define SUPER_FILES_CLIPBOARD_MONITOR_H

#include <gtk/gtk.h>

#define SUPER_FILES_TYPE_CLIPBOARD_MONITOR super_files_clipboard_monitor_get_type()
#define SUPER_FILES_CLIPBOARD_MONITOR(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_CLIPBOARD_MONITOR, SuperFilesClipboardMonitor))
#define SUPER_FILES_CLIPBOARD_MONITOR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_CLIPBOARD_MONITOR, SuperFilesClipboardMonitorClass))
#define SUPER_FILES_IS_CLIPBOARD_MONITOR(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_CLIPBOARD_MONITOR))
#define SUPER_FILES_IS_CLIPBOARD_MONITOR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_CLIPBOARD_MONITOR))
#define SUPER_FILES_CLIPBOARD_MONITOR_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_CLIPBOARD_MONITOR, SuperFilesClipboardMonitorClass))

typedef struct SuperFilesClipboardMonitorDetails SuperFilesClipboardMonitorDetails;
typedef struct SuperFilesClipboardInfo SuperFilesClipboardInfo;

typedef struct {
	GObject parent_slot;

	SuperFilesClipboardMonitorDetails *details;
} SuperFilesClipboardMonitor;

typedef struct {
	GObjectClass parent_slot;
  
	void (* clipboard_changed) (SuperFilesClipboardMonitor *monitor);
	void (* clipboard_info) (SuperFilesClipboardMonitor *monitor,
	                         SuperFilesClipboardInfo *info);
} SuperFilesClipboardMonitorClass;

struct SuperFilesClipboardInfo {
	GList *files;
	gboolean cut;
};

GType   super_files_clipboard_monitor_get_type (void);

SuperFilesClipboardMonitor *   super_files_clipboard_monitor_get (void);
void super_files_clipboard_monitor_set_clipboard_info (SuperFilesClipboardMonitor *monitor,
                                                    SuperFilesClipboardInfo *info);
SuperFilesClipboardInfo * super_files_clipboard_monitor_get_clipboard_info (SuperFilesClipboardMonitor *monitor);
void super_files_clipboard_monitor_emit_changed (void);

void super_files_clear_clipboard_callback (GtkClipboard *clipboard,
                                        gpointer      user_data);
void super_files_get_clipboard_callback   (GtkClipboard     *clipboard,
                                        GtkSelectionData *selection_data,
                                        guint             info,
                                        gpointer          user_data);



#endif /* SUPER_FILES_CLIPBOARD_MONITOR_H */

