/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-window-pane.h: Super Files window pane

   Copyright (C) 2008 Free Software Foundation, Inc.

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

   Author: Holger Berndt <berndth@gmx.de>
*/

#ifndef SUPER_FILES_WINDOW_PANE_H
#define SUPER_FILES_WINDOW_PANE_H

#include <glib-object.h>

#include "super-files-window.h"

#include <libsuper-files-private/super-files-icon-info.h>

#define SUPER_FILES_TYPE_WINDOW_PANE	 (super_files_window_pane_get_type())
#define SUPER_FILES_WINDOW_PANE_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_WINDOW_PANE, SuperFilesWindowPaneClass))
#define SUPER_FILES_WINDOW_PANE(obj)	 (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_WINDOW_PANE, SuperFilesWindowPane))
#define SUPER_FILES_IS_WINDOW_PANE(obj)      (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_WINDOW_PANE))
#define SUPER_FILES_IS_WINDOW_PANE_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_WINDOW_PANE))
#define SUPER_FILES_WINDOW_PANE_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_WINDOW_PANE, SuperFilesWindowPaneClass))

struct _SuperFilesWindowPaneClass {
	GtkBoxClass parent_class;
};

/* A SuperFilesWindowPane is a layer between a slot and a window.
 * Each slot is contained in one pane, and each pane can contain
 * one or more slots. It also supports the notion of an "active slot".
 * On the other hand, each pane is contained in a window, while each
 * window can contain one or multiple panes. Likewise, the window has
 * the notion of an "active pane".
 *
 * A navigation window may have one or more panes.
 */
struct _SuperFilesWindowPane {
	GtkBox parent;

	/* hosting window */
	SuperFilesWindow *window;

	/* available slots, and active slot.
	 * Both of them may never be NULL. */
	GList *slots;
	SuperFilesWindowSlot *active_slot;

	/* location bar */
	GtkWidget *location_bar;
	GtkWidget *path_bar;
	GtkWidget *search_bar;
	GtkWidget *tool_bar;

	gboolean temporary_navigation_bar;
	gboolean temporary_search_bar;

	gboolean show_location_entry;

	/* notebook */
	GtkWidget *notebook;

	GtkActionGroup *action_group;
	GtkActionGroup *toolbar_action_group;

	GtkWidget *last_focus_widget;
};

GType super_files_window_pane_get_type (void);

SuperFilesWindowPane *super_files_window_pane_new (SuperFilesWindow *window);

SuperFilesWindowSlot *super_files_window_pane_open_slot (SuperFilesWindowPane *pane,
					    SuperFilesWindowOpenSlotFlags flags);
/* This removes the slot from the given pane but does not close the pane and/or
 * window as well if there are no more slots left afterwards. This
 * functionality is provided by `super_files_window_pane_close_slot' below.
 */
void super_files_window_pane_remove_slot_unsafe (SuperFilesWindowPane *pane,
					  SuperFilesWindowSlot *slot);

void super_files_window_pane_sync_location_widgets (SuperFilesWindowPane *pane);
void super_files_window_pane_sync_search_widgets (SuperFilesWindowPane *pane);
void super_files_window_pane_set_active (SuperFilesWindowPane *pane, gboolean is_active);
void super_files_window_pane_close_slot (SuperFilesWindowPane *pane, SuperFilesWindowSlot *slot);
GtkActionGroup * super_files_window_pane_get_toolbar_action_group (SuperFilesWindowPane   *pane);
void super_files_window_pane_grab_focus (SuperFilesWindowPane *pane);
void super_files_window_pane_sync_up_actions (SuperFilesWindowPane *pane);
/* bars */
void     super_files_window_pane_ensure_location_bar (SuperFilesWindowPane *pane);

#endif /* SUPER_FILES_WINDOW_PANE_H */
