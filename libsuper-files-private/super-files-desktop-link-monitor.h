/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-desktop-link-monitor.h: singleton that manages the desktop links
    
   Copyright (C) 2003 Red Hat, Inc.
  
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

#ifndef SUPER_FILES_DESKTOP_LINK_MONITOR_H
#define SUPER_FILES_DESKTOP_LINK_MONITOR_H

#include <gtk/gtk.h>
#include <libsuper-files-private/super-files-desktop-link.h>

#define SUPER_FILES_TYPE_DESKTOP_LINK_MONITOR super_files_desktop_link_monitor_get_type()
#define SUPER_FILES_DESKTOP_LINK_MONITOR(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_DESKTOP_LINK_MONITOR, SuperFilesDesktopLinkMonitor))
#define SUPER_FILES_DESKTOP_LINK_MONITOR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_DESKTOP_LINK_MONITOR, SuperFilesDesktopLinkMonitorClass))
#define SUPER_FILES_IS_DESKTOP_LINK_MONITOR(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_DESKTOP_LINK_MONITOR))
#define SUPER_FILES_IS_DESKTOP_LINK_MONITOR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_DESKTOP_LINK_MONITOR))
#define SUPER_FILES_DESKTOP_LINK_MONITOR_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_DESKTOP_LINK_MONITOR, SuperFilesDesktopLinkMonitorClass))

typedef struct SuperFilesDesktopLinkMonitorDetails SuperFilesDesktopLinkMonitorDetails;

typedef struct {
	GObject parent_slot;
	SuperFilesDesktopLinkMonitorDetails *details;
} SuperFilesDesktopLinkMonitor;

typedef struct {
	GObjectClass parent_slot;
} SuperFilesDesktopLinkMonitorClass;

GType   super_files_desktop_link_monitor_get_type (void);

SuperFilesDesktopLinkMonitor *   super_files_desktop_link_monitor_get (void);
void super_files_desktop_link_monitor_delete_link (SuperFilesDesktopLinkMonitor *monitor,
						SuperFilesDesktopLink *link,
						GtkWidget *parent_view);

/* Used by super-files-desktop-link.c */
char * super_files_desktop_link_monitor_make_filename_unique (SuperFilesDesktopLinkMonitor *monitor,
							   const char *filename);

#endif /* SUPER_FILES_DESKTOP_LINK_MONITOR_H */
