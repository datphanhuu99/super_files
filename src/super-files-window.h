/* -*- Mode: C; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 8 -*- */

/*
 *  Super Files
 *
 *  Copyright (C) 1999, 2000 Red Hat, Inc.
 *  Copyright (C) 1999, 2000, 2001 Eazel, Inc.
 *
 *  Super Files is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License as
 *  published by the Free Software Foundation; either version 2 of the
 *  License, or (at your option) any later version.
 *
 *  Super Files is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 *
 *  Authors: Elliot Lee <sopwith@redhat.com>
 *           Darin Adler <darin@bentspoon.com>
 *
 */
/* super-files-window.h: Interface of the main window object */

#ifndef SUPER_FILES_WINDOW_H
#define SUPER_FILES_WINDOW_H

#include <gtk/gtk.h>
#include <eel/eel-glib-extensions.h>
#include <libsuper-files-private/super-files-bookmark.h>
#include <libsuper-files-private/super-files-search-directory.h>

#include "super-files-navigation-state.h"
#include "super-files-view.h"
#include "super-files-window-types.h"

#define SUPER_FILES_TYPE_WINDOW super_files_window_get_type()
#define SUPER_FILES_WINDOW(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_WINDOW, SuperFilesWindow))
#define SUPER_FILES_WINDOW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_WINDOW, SuperFilesWindowClass))
#define SUPER_FILES_IS_WINDOW(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_WINDOW))
#define SUPER_FILES_IS_WINDOW_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_WINDOW))
#define SUPER_FILES_WINDOW_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_WINDOW, SuperFilesWindowClass))

typedef enum {
        SUPER_FILES_WINDOW_SHOW_HIDDEN_FILES_ENABLE,
        SUPER_FILES_WINDOW_SHOW_HIDDEN_FILES_DISABLE
} SuperFilesWindowShowHiddenFilesMode;

typedef enum {
        SUPER_FILES_WINDOW_NOT_SHOWN,
        SUPER_FILES_WINDOW_POSITION_SET,
        SUPER_FILES_WINDOW_SHOULD_SHOW
} SuperFilesWindowShowState;

typedef enum {
	SUPER_FILES_WINDOW_OPEN_SLOT_NONE = 0,
	SUPER_FILES_WINDOW_OPEN_SLOT_APPEND = 1
}  SuperFilesWindowOpenSlotFlags;

enum {
    SORT_NULL = -1,
    SORT_ASCENDING = 0,
    SORT_DESCENDING = 1
};

#define SUPER_FILES_WINDOW_SIDEBAR_PLACES "places"
#define SUPER_FILES_WINDOW_SIDEBAR_TREE "tree"

typedef struct SuperFilesWindowDetails SuperFilesWindowDetails;

typedef struct {
        GtkApplicationWindowClass parent_spot;

	/* Function pointers for overriding, without corresponding signals */

        void   (* sync_title) (SuperFilesWindow *window,
			       SuperFilesWindowSlot *slot);
        SuperFilesIconInfo * (* get_icon) (SuperFilesWindow *window,
                                         SuperFilesWindowSlot *slot);

        void   (* prompt_for_location) (SuperFilesWindow *window, const char *initial);
        void   (* close) (SuperFilesWindow *window);

        /* Signals used only for keybindings */
        void   (* go_up)  (SuperFilesWindow *window);
	void   (* reload) (SuperFilesWindow *window);
} SuperFilesWindowClass;

struct SuperFilesWindow {
        GtkApplicationWindow parent_object;
        
        SuperFilesWindowDetails *details;
};

GType            super_files_window_get_type             (void);
SuperFilesWindow *     super_files_window_new                  (GtkApplication    *application,
                                                   GdkScreen         *screen);
void             super_files_window_close                (SuperFilesWindow    *window);

void             super_files_window_connect_content_view (SuperFilesWindow    *window,
						       SuperFilesView      *view);
void             super_files_window_disconnect_content_view (SuperFilesWindow    *window,
							  SuperFilesView      *view);

void             super_files_window_go_to                (SuperFilesWindow    *window,
                                                       GFile             *location);
void             super_files_window_go_to_tab            (SuperFilesWindow    *window,
                                                       GFile             *location);
void             super_files_window_go_to_full           (SuperFilesWindow    *window,
                                                       GFile             *location,
                                                       SuperFilesWindowGoToCallback callback,
                                                       gpointer           user_data);
void             super_files_window_new_tab              (SuperFilesWindow    *window);

GtkUIManager *   super_files_window_get_ui_manager       (SuperFilesWindow    *window);
GtkActionGroup * super_files_window_get_main_action_group (SuperFilesWindow   *window);
SuperFilesNavigationState *
                 super_files_window_get_navigation_state (SuperFilesWindow    *window);

void                 super_files_window_report_load_complete     (SuperFilesWindow *window,
                                                               SuperFilesView *view);

SuperFilesWindowSlot * super_files_window_get_extra_slot       (SuperFilesWindow *window);
SuperFilesWindowShowHiddenFilesMode
                     super_files_window_get_hidden_files_mode (SuperFilesWindow *window);
void                 super_files_window_set_hidden_files_mode (SuperFilesWindow *window,
                                                            SuperFilesWindowShowHiddenFilesMode  mode);
void                 super_files_window_report_load_underway  (SuperFilesWindow *window,
                                                            SuperFilesView *view);
void                 super_files_window_view_visible          (SuperFilesWindow *window,
                                                            SuperFilesView *view);
GList *              super_files_window_get_panes             (SuperFilesWindow *window);
SuperFilesWindowSlot * super_files_window_get_active_slot       (SuperFilesWindow *window);
void                 super_files_window_push_status           (SuperFilesWindow *window,
                                                            const char *text);
GtkWidget *          super_files_window_ensure_location_bar   (SuperFilesWindow *window);
void                 super_files_window_sync_location_widgets (SuperFilesWindow *window);
void                 super_files_window_sync_search_widgets   (SuperFilesWindow *window);
void                 super_files_window_grab_focus            (SuperFilesWindow *window);
void                 super_files_window_sync_create_folder_button (SuperFilesWindow *window);
void     super_files_window_hide_sidebar         (SuperFilesWindow *window);
void     super_files_window_show_sidebar         (SuperFilesWindow *window);
void     super_files_window_back_or_forward      (SuperFilesWindow *window,
                                               gboolean        back,
                                               guint           distance,
                                               SuperFilesWindowOpenFlags flags);
void     super_files_window_split_view_on        (SuperFilesWindow *window);
void     super_files_window_split_view_off       (SuperFilesWindow *window);
gboolean super_files_window_split_view_showing   (SuperFilesWindow *window);

void     super_files_window_edit_file            (SuperFilesWindow *window, GFile *location);
void     super_files_window_flash_status         (SuperFilesWindow *window, const char *message);
void     super_files_window_set_editor_minimap   (SuperFilesWindow *window, gboolean show);
gboolean super_files_window_editor_minimap_showing (SuperFilesWindow *window);
gboolean super_files_window_editor_showing       (SuperFilesWindow *window);
gboolean super_files_window_close_editor         (SuperFilesWindow *window);
void     super_files_window_preview_pane_on      (SuperFilesWindow *window);
void     super_files_window_preview_pane_off     (SuperFilesWindow *window);
gboolean super_files_window_preview_pane_showing (SuperFilesWindow *window);
gboolean super_files_window_preview_pane_toggle_playback (SuperFilesWindow *window);
void     super_files_window_update_preview_pane  (SuperFilesWindow *window);

gboolean super_files_window_disable_chrome_mapping (GValue *value,
                                                 GVariant *variant,
                                                 gpointer user_data);

void     super_files_window_set_sidebar_id (SuperFilesWindow *window,
                                    const gchar *id);

const gchar *    super_files_window_get_sidebar_id (SuperFilesWindow *window);

void    super_files_window_set_show_sidebar (SuperFilesWindow *window,
                                      gboolean show);

gboolean  super_files_window_get_show_sidebar (SuperFilesWindow *window);

const gchar *super_files_window_get_ignore_meta_view_id (SuperFilesWindow *window);
void         super_files_window_set_ignore_meta_view_id (SuperFilesWindow *window, const gchar *id);
gint         super_files_window_get_ignore_meta_zoom_level (SuperFilesWindow *window);
void         super_files_window_set_ignore_meta_zoom_level (SuperFilesWindow *window, gint level);
GList       *super_files_window_get_ignore_meta_visible_columns (SuperFilesWindow *window);
void         super_files_window_set_ignore_meta_visible_columns (SuperFilesWindow *window, GList *list);
GList       *super_files_window_get_ignore_meta_column_order (SuperFilesWindow *window);
void         super_files_window_set_ignore_meta_column_order (SuperFilesWindow *window, GList *list);
const gchar *super_files_window_get_ignore_meta_sort_column (SuperFilesWindow *window);
void         super_files_window_set_ignore_meta_sort_column (SuperFilesWindow *window, const gchar *column);
gint         super_files_window_get_ignore_meta_sort_direction (SuperFilesWindow *window);
void         super_files_window_set_ignore_meta_sort_direction (SuperFilesWindow *window, gint direction);

void         super_files_window_clear_secondary_pane_location (SuperFilesWindow *window);
SuperFilesWindowOpenFlags super_files_event_get_window_open_flags   (void);

void super_files_window_slot_added (SuperFilesWindow *window,  SuperFilesWindowSlot *slot);
void super_files_window_slot_removed (SuperFilesWindow *window,  SuperFilesWindowSlot *slot);

#endif
