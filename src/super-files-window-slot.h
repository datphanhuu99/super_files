/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-window-slot.h: Super Files window slot
 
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
  
   Author: Christian Neumair <cneumair@gnome.org>
*/

#ifndef SUPER_FILES_WINDOW_SLOT_H
#define SUPER_FILES_WINDOW_SLOT_H

#include "super-files-view.h"
#include "super-files-window-types.h"
#include "super-files-query-editor.h"

#define SUPER_FILES_TYPE_WINDOW_SLOT	 (super_files_window_slot_get_type())
#define SUPER_FILES_WINDOW_SLOT_CLASS(k)     (G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_WINDOW_SLOT, SuperFilesWindowSlotClass))
#define SUPER_FILES_WINDOW_SLOT(obj)	 (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_WINDOW_SLOT, SuperFilesWindowSlot))
#define SUPER_FILES_IS_WINDOW_SLOT(obj)      (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_WINDOW_SLOT))
#define SUPER_FILES_IS_WINDOW_SLOT_CLASS(k)  (G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_WINDOW_SLOT))
#define SUPER_FILES_WINDOW_SLOT_GET_CLASS(o) (G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_WINDOW_SLOT, SuperFilesWindowSlotClass))

typedef enum {
	SUPER_FILES_LOCATION_CHANGE_STANDARD,
	SUPER_FILES_LOCATION_CHANGE_BACK,
	SUPER_FILES_LOCATION_CHANGE_FORWARD,
	SUPER_FILES_LOCATION_CHANGE_RELOAD
} SuperFilesLocationChangeType;

struct SuperFilesWindowSlotClass {
	GtkBoxClass parent_class;

	/* wrapped SuperFilesWindowInfo signals, for overloading */
	void (* active)		(SuperFilesWindowSlot *slot);
	void (* inactive)	(SuperFilesWindowSlot *slot);
	void (* changed_pane)	(SuperFilesWindowSlot *slot);
};

/* Each SuperFilesWindowSlot corresponds to a location in the window
 * for displaying a SuperFilesView, i.e. a tab.
 */
struct SuperFilesWindowSlot {
	GtkBox parent;

	SuperFilesWindowPane *pane;

	/* slot contains
 	 *  1) an event box containing extra_location_widgets
 	 *  2) the view box for the content view
 	 */
	GtkWidget *extra_location_widgets;

	GtkWidget *view_overlay;
	GtkWidget *floating_bar;
    GtkWidget *cache_bar;
    GtkWidget *no_search_results_box;
    GtkWidget *no_results_label;

    GtkWidget *filter_bar;
    GtkWidget *filter_bar_revealer;
    gulong filter_activate_handler_id;

	guint set_status_timeout_id;
	guint loading_timeout_id;

	SuperFilesView *content_view;
	SuperFilesView *new_content_view;

	/* Information about bookmarks */
	SuperFilesBookmark *current_location_bookmark;
	SuperFilesBookmark *last_location_bookmark;

	/* Current location. */
	GFile *location;
	char *title;
	char *status_text;

	SuperFilesFile *viewed_file;
	gboolean viewed_file_seen;
	gboolean viewed_file_in_trash;

	gboolean allow_stop;

	SuperFilesQueryEditor *query_editor;
	GtkWidget *query_editor_revealer;
	gulong qe_changed_id;
	gulong qe_cancel_id;

	/* New location. */
	SuperFilesLocationChangeType location_change_type;
	guint location_change_distance;
	GFile *pending_location;
	char *pending_scroll_to;
	GList *pending_selection;
	SuperFilesFile *determine_view_file;
	GCancellable *mount_cancellable;
	GError *mount_error;
	gboolean tried_mount;
	SuperFilesWindowGoToCallback open_callback;
	gpointer open_callback_user_data;

	gboolean needs_reload;

	GCancellable *find_mount_cancellable;

	gboolean visible;

	/* Back/Forward chain, and history list. 
	 * The data in these lists are SuperFilesBookmark pointers.
	 */
	GList *back_list, *forward_list;
};

GType   super_files_window_slot_get_type (void);

SuperFilesWindowSlot * super_files_window_slot_new (SuperFilesWindowPane *pane);

void    super_files_window_slot_update_title		   (SuperFilesWindowSlot *slot);
void    super_files_window_slot_update_icon		   (SuperFilesWindowSlot *slot);
void    super_files_window_slot_set_query_editor_visible	   (SuperFilesWindowSlot *slot,
							    gboolean            visible);

GFile * super_files_window_slot_get_location		   (SuperFilesWindowSlot *slot);
char *  super_files_window_slot_get_location_uri		   (SuperFilesWindowSlot *slot);

void super_files_window_slot_queue_reload (SuperFilesWindowSlot *slot,
                                    gboolean        clear_thumbs);
void super_files_window_slot_force_reload (SuperFilesWindowSlot *slot);

/* convenience wrapper without selection and callback/user_data */
#define super_files_window_slot_open_location(slot, location, flags)\
	super_files_window_slot_open_location_full(slot, location, flags, NULL, NULL, NULL)

void super_files_window_slot_open_location_full (SuperFilesWindowSlot *slot,
					      GFile *location,
					      SuperFilesWindowOpenFlags flags,
					      GList *new_selection, /* SuperFilesFile list */
					      SuperFilesWindowGoToCallback callback,
					      gpointer user_data);

void			super_files_window_slot_stop_loading	      (SuperFilesWindowSlot	*slot);

void			super_files_window_slot_set_content_view	      (SuperFilesWindowSlot	*slot,
								       const char		*id);
const char	       *super_files_window_slot_get_content_view_id      (SuperFilesWindowSlot	*slot);
gboolean		super_files_window_slot_content_view_matches_iid (SuperFilesWindowSlot	*slot,
								       const char		*iid);

void    super_files_window_slot_go_home			   (SuperFilesWindowSlot *slot,
							    SuperFilesWindowOpenFlags flags);
void    super_files_window_slot_go_up                         (SuperFilesWindowSlot *slot,
							    SuperFilesWindowOpenFlags flags);
void    super_files_window_slot_set_content_view_widget	   (SuperFilesWindowSlot *slot,
							    SuperFilesView       *content_view);
void    super_files_window_slot_set_viewed_file		   (SuperFilesWindowSlot *slot,
							    SuperFilesFile      *file);
void    super_files_window_slot_set_allow_stop		   (SuperFilesWindowSlot *slot,
							    gboolean	    allow_stop);
void    super_files_window_slot_set_status			   (SuperFilesWindowSlot *slot,
							    const char	 *status,
							    const char   *short_status,
                                gboolean      location_loading);

void    super_files_window_slot_add_extra_location_widget     (SuperFilesWindowSlot *slot,
							    GtkWidget       *widget);
void    super_files_window_slot_remove_extra_location_widgets (SuperFilesWindowSlot *slot);

SuperFilesView * super_files_window_slot_get_current_view     (SuperFilesWindowSlot *slot);
char           * super_files_window_slot_get_current_uri      (SuperFilesWindowSlot *slot);
SuperFilesWindow * super_files_window_slot_get_window           (SuperFilesWindowSlot *slot);
void           super_files_window_slot_make_hosting_pane_active (SuperFilesWindowSlot *slot);

gboolean super_files_window_slot_should_close_with_mount (SuperFilesWindowSlot *slot,
						       GMount *mount);

void super_files_window_slot_clear_forward_list (SuperFilesWindowSlot *slot);
void super_files_window_slot_clear_back_list    (SuperFilesWindowSlot *slot);

void super_files_window_slot_check_bad_cache_bar (SuperFilesWindowSlot *slot);

void super_files_window_slot_set_show_thumbnails (SuperFilesWindowSlot *slot,
                                           gboolean show_thumbnails);

void super_files_window_slot_hide_filter_bar (SuperFilesWindowSlot *slot);

#endif /* SUPER_FILES_WINDOW_SLOT_H */
