/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/* super-files-view.h
 *
 * Copyright (C) 1999, 2000  Free Software Foundaton
 * Copyright (C) 2000, 2001  Eazel, Inc.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Authors: Ettore Perazzoli
 * 	    Darin Adler <darin@bentspoon.com>
 * 	    John Sullivan <sullivan@eazel.com>
 *          Pavel Cisler <pavel@eazel.com>
 */

#ifndef SUPER_FILES_VIEW_H
#define SUPER_FILES_VIEW_H

#include <gtk/gtk.h>
#include <gio/gio.h>

#define SUPER_FILES_FILTER_NO_MATCH G_MAXINT

#include <libsuper-files-private/super-files-directory.h>
#include <libsuper-files-private/super-files-file.h>
#include <libsuper-files-private/super-files-icon-container.h>
#include <libsuper-files-private/super-files-link.h>

typedef struct SuperFilesView SuperFilesView;
typedef struct SuperFilesViewClass SuperFilesViewClass;

#include "super-files-window.h"
#include "super-files-window-slot.h"
#include "super-files-filter-bar.h"

#define SUPER_FILES_TYPE_VIEW super_files_view_get_type()
#define SUPER_FILES_VIEW(obj)\
	(G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_VIEW, SuperFilesView))
#define SUPER_FILES_VIEW_CLASS(klass)\
	(G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_VIEW, SuperFilesViewClass))
#define SUPER_FILES_IS_VIEW(obj)\
	(G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_VIEW))
#define SUPER_FILES_IS_VIEW_CLASS(klass)\
	(G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_VIEW))
#define SUPER_FILES_VIEW_GET_CLASS(obj)\
	(G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_VIEW, SuperFilesViewClass))

typedef struct SuperFilesViewDetails SuperFilesViewDetails;

struct SuperFilesView {
	GtkScrolledWindow parent;

	SuperFilesViewDetails *details;
};

struct SuperFilesViewClass {
	GtkScrolledWindowClass parent_class;

	/* The 'clear' signal is emitted to empty the view of its contents.
	 * It must be replaced by each subclass.
	 */
	void 	(* clear) 		 (SuperFilesView *view);
	
	/* The 'begin_file_changes' signal is emitted before a set of files
	 * are added to the view. It can be replaced by a subclass to do any 
	 * necessary preparation for a set of new files. The default
	 * implementation does nothing.
	 */
	void 	(* begin_file_changes) (SuperFilesView *view);
	
	/* The 'add_file' signal is emitted to add one file to the view.
	 * It must be replaced by each subclass.
	 */
	void    (* add_file) 		 (SuperFilesView *view,
					  SuperFilesFile *file,
					  SuperFilesDirectory *directory);
	void    (* remove_file)		 (SuperFilesView *view,
					  SuperFilesFile *file,
					  SuperFilesDirectory *directory);

	/* The 'file_changed' signal is emitted to signal a change in a file,
	 * including the file being removed.
	 * It must be replaced by each subclass.
	 */
	void 	(* file_changed)         (SuperFilesView *view,
					  SuperFilesFile *file,
					  SuperFilesDirectory *directory);

	/* The 'end_file_changes' signal is emitted after a set of files
	 * are added to the view. It can be replaced by a subclass to do any 
	 * necessary cleanup (typically, cleanup for code in begin_file_changes).
	 * The default implementation does nothing.
	 */
	void 	(* end_file_changes)    (SuperFilesView *view);
	
	/* The 'begin_loading' signal is emitted before any of the contents
	 * of a directory are added to the view. It can be replaced by a 
	 * subclass to do any necessary preparation to start dealing with a
	 * new directory. The default implementation does nothing.
	 */
	void 	(* begin_loading) 	 (SuperFilesView *view);

	/* The 'end_loading' signal is emitted after all of the contents
	 * of a directory are added to the view. It can be replaced by a 
	 * subclass to do any necessary clean-up. The default implementation 
	 * does nothing.
	 *
	 * If all_files_seen is true, the handler may assume that
	 * no load error ocurred, and all files of the underlying
	 * directory were loaded.
	 *
	 * Otherwise, end_loading was emitted due to cancellation,
	 * which usually means that not all files are available.
	 */
	void 	(* end_loading) 	 (SuperFilesView *view,
					  gboolean all_files_seen);

	/* The 'load_error' signal is emitted when the directory model
	 * reports an error in the process of monitoring the directory's
	 * contents.  The load error indicates that the process of 
	 * loading the contents has ended, but the directory is still
	 * being monitored. The default implementation handles common
	 * load failures like ACCESS_DENIED.
	 */
	void    (* load_error)           (SuperFilesView *view,
					  GError *error);

	/* Function pointers that don't have corresponding signals */

        /* reset_to_defaults is a function pointer that subclasses must 
         * override to set sort order, zoom level, etc to match default
         * values. 
         */
        void     (* reset_to_defaults)	         (SuperFilesView *view);

	/* get_backing uri is a function pointer for subclasses to
	 * override. Subclasses may replace it with a function that
	 * returns the URI for the location where to create new folders,
	 * files, links and paste the clipboard to.
	 */

	char *	(* get_backing_uri)		(SuperFilesView *view);

	/* get_selection is not a signal; it is just a function pointer for
	 * subclasses to replace (override). Subclasses must replace it
	 * with a function that returns a newly-allocated GList of
	 * SuperFilesFile pointers.
	 */
	GList *	(* get_selection) 	 	(SuperFilesView *view);

    /* peek_selection is not a signal; it is just a function pointer for
     * subclasses to replace (override). Subclasses must replace it
     * with a function that returns a pointer to the existing container
     * selection list.
     */
    GList * (* peek_selection)       (SuperFilesView *view);

    /* get_selection_count is not a signal; it is just a function pointer for
     * subclasses to replace (override). Subclasses must replace it
     * with a function that returns the current selection count.
     */
    gint    (* get_selection_count)       (SuperFilesView *view);

	/* get_selection_for_file_transfer  is a function pointer for
	 * subclasses to replace (override). Subclasses must replace it
	 * with a function that returns a newly-allocated GList of
	 * SuperFilesFile pointers. The difference from get_selection is
	 * that any files in the selection that also has a parent folder
	 * in the selection is not included.
	 */
	GList *	(* get_selection_for_file_transfer)(SuperFilesView *view);
	
        /* select_all is a function pointer that subclasses must override to
         * select all of the items in the view */
        void     (* select_all)	         	(SuperFilesView *view);

        /* set_selection is a function pointer that subclasses must
         * override to select the specified items (and unselect all
         * others). The argument is a list of SuperFilesFiles. */

        void     (* set_selection)	 	(SuperFilesView *view,
        					 GList *selection);
        					 
        /* invert_selection is a function pointer that subclasses must
         * override to invert selection. */

        void     (* invert_selection)	 	(SuperFilesView *view);

	/* Return an array of locations of selected icons in their view. */
	GArray * (* get_selected_icon_locations) (SuperFilesView *view);

	guint    (* get_item_count)             (SuperFilesView *view);

        /* bump_zoom_level is a function pointer that subclasses must override
         * to change the zoom level of an object. */
        void    (* bump_zoom_level)      	(SuperFilesView *view,
					  	 int zoom_increment);

        /* zoom_to_level is a function pointer that subclasses must override
         * to set the zoom level of an object to the specified level. */
        void    (* zoom_to_level) 		(SuperFilesView *view,
                                                 SuperFilesZoomLevel level);

        SuperFilesZoomLevel (* get_zoom_level)    (SuperFilesView *view);

	/* restore_default_zoom_level is a function pointer that subclasses must override
         * to restore the zoom level of an object to a default setting. */
        void    (* restore_default_zoom_level) (SuperFilesView *view);

    /* return the default zoom level for the current view */
        SuperFilesZoomLevel  (* get_default_zoom_level)   (SuperFilesView *view);
        /* can_zoom_in is a function pointer that subclasses must override to
         * return whether the view is at maximum size (furthest-in zoom level) */
        gboolean (* can_zoom_in)	 	(SuperFilesView *view);

        /* can_zoom_out is a function pointer that subclasses must override to
         * return whether the view is at minimum size (furthest-out zoom level) */
        gboolean (* can_zoom_out)	 	(SuperFilesView *view);
        
        /* reveal_selection is a function pointer that subclasses may
         * override to make sure the selected items are sufficiently
         * apparent to the user (e.g., scrolled into view). By default,
         * this does nothing.
         */
        void     (* reveal_selection)	 	(SuperFilesView *view);

        /* merge_menus is a function pointer that subclasses can override to
         * add their own menu items to the window's menu bar.
         * If overridden, subclasses must call parent class's function.
         */
        void    (* merge_menus)         	(SuperFilesView *view);
        void    (* unmerge_menus)         	(SuperFilesView *view);

        /* update_menus is a function pointer that subclasses can override to
         * update the sensitivity or wording of menu items in the menu bar.
         * It is called (at least) whenever the selection changes. If overridden, 
         * subclasses must call parent class's function.
         */
        void    (* update_menus)         	(SuperFilesView *view);

	/* sort_files is a function pointer that subclasses can override
	 * to provide a sorting order to determine which files should be
	 * presented when only a partial list is provided.
	 */
	int     (* compare_files)              (SuperFilesView *view,
						SuperFilesFile    *a,
						SuperFilesFile    *b);

	/* using_manual_layout is a function pointer that subclasses may
	 * override to control whether or not items can be freely positioned
	 * on the user-visible area.
	 * Note that this value is not guaranteed to be constant within the
	 * view's lifecycle. */
	gboolean (* using_manual_layout)     (SuperFilesView *view);

	/* is_read_only is a function pointer that subclasses may
	 * override to control whether or not the user is allowed to
	 * change the contents of the currently viewed directory. The
	 * default implementation checks the permissions of the
	 * directory.
	 */
	gboolean (* is_read_only)	        (SuperFilesView *view);

	/* is_empty is a function pointer that subclasses must
	 * override to report whether the view contains any items.
	 */
	gboolean (* is_empty)                   (SuperFilesView *view);

	gboolean (* can_rename_file)            (SuperFilesView *view,
						 SuperFilesFile *file);
	/* select_all specifies whether the whole filename should be selected
	 * or only its basename (i.e. everything except the extension)
	 * */
	void	 (* start_renaming_file)        (SuperFilesView *view,
                                                 SuperFilesFile *file,
						 gboolean select_all);

	/* convert *point from widget's coordinate system to a coordinate
	 * system used for specifying file operation positions, which is view-specific.
	 *
	 * This is used by the the icon view, which converts the screen position to a zoom
	 * level-independent coordinate system.
	 */
	void (* widget_to_file_operation_position) (SuperFilesView *view,
						    GdkPoint     *position);

	/* Preference change callbacks, overriden by icon and list views. 
	 * Icon and list views respond by synchronizing to the new preference
	 * values and forcing an update if appropriate.
	 */
    void    (* click_policy_changed)       (SuperFilesView *view);
	void	(* click_to_rename_mode_changed)   (SuperFilesView *view);
	void	(* sort_directories_first_changed) (SuperFilesView *view);
	void	(* sort_favorites_first_changed) (SuperFilesView *view);

	/* Get the id string for this view. Its a constant string, not memory managed */
	const char *   (* get_view_id)            (SuperFilesView          *view);

	/* Return the uri of the first visible file */	
	char *         (* get_first_visible_file) (SuperFilesView          *view);
	/* Scroll the view so that the file specified by the uri is at the top
	   of the view */
	void           (* scroll_to_file)	  (SuperFilesView          *view,
						   const char            *uri);

	void    (* update_filter_text)             (SuperFilesView *view,
						   const char  *filter_text);

	void    (* select_first)                   (SuperFilesView *view);

        /* Signals used only for keybindings */
        gboolean (* trash)                         (SuperFilesView *view);
        gboolean (* delete)                        (SuperFilesView *view);

	/* Returns the current sort attribute string, or NULL if unknown/default */
	const gchar * (* get_sort_attribute)       (SuperFilesView *view);
};

/* GObject support */
GType               super_files_view_get_type                         (void);

/* Functions callable from the user interface and elsewhere. */
SuperFilesWindow     *super_files_view_get_super_files_window              (SuperFilesView  *view);
SuperFilesWindowSlot *super_files_view_get_super_files_window_slot     (SuperFilesView  *view);
char *              super_files_view_get_uri                          (SuperFilesView  *view);

void                super_files_view_display_selection_info           (SuperFilesView  *view);

GdkAtom	            super_files_view_get_copied_files_atom            (SuperFilesView  *view);
gboolean            super_files_view_get_active                       (SuperFilesView  *view);

/* Wrappers for signal emitters. These are normally called 
 * only by SuperFilesView itself. They have corresponding signals
 * that observers might want to connect with.
 */
gboolean            super_files_view_get_loading                      (SuperFilesView  *view);

/* Hooks for subclasses to call. These are normally called only by 
 * SuperFilesView and its subclasses
 */
void                super_files_view_activate_files                   (SuperFilesView        *view,
								    GList                  *files,
								    SuperFilesWindowOpenFlags flags,
								    gboolean                confirm_multiple);
void                super_files_view_activate_file (SuperFilesView *view,
                                             SuperFilesFile *file,
                                             SuperFilesWindowOpenFlags flags);
void                super_files_view_preview_files                    (SuperFilesView        *view,
								    GList               *files,
								    GArray              *locations);
void                super_files_view_start_batching_selection_changes (SuperFilesView  *view);
void                super_files_view_stop_batching_selection_changes  (SuperFilesView  *view);
void                super_files_view_notify_selection_changed         (SuperFilesView  *view);
GtkUIManager *      super_files_view_get_ui_manager                   (SuperFilesView  *view);
SuperFilesDirectory  *super_files_view_get_model                        (SuperFilesView  *view);
SuperFilesFile       *super_files_view_get_directory_as_file            (SuperFilesView  *view);
void            super_files_view_update_actions_and_extensions        (SuperFilesView *view);

void                super_files_view_pop_up_background_context_menu   (SuperFilesView  *view,
								    GdkEventButton   *event);
void                super_files_view_pop_up_selection_context_menu    (SuperFilesView  *view,
								    GdkEventButton   *event); 
gboolean            super_files_view_should_show_file                 (SuperFilesView  *view,
								    SuperFilesFile     *file);
gboolean	    super_files_view_should_sort_directories_first    (SuperFilesView  *view);
gboolean	    super_files_view_should_sort_favorites_first    (SuperFilesView  *view);
void                super_files_view_ignore_hidden_file_preferences   (SuperFilesView  *view);
void                super_files_view_set_show_foreign                 (SuperFilesView  *view,
								    gboolean          show_foreign);
gboolean            super_files_view_handle_scroll_event              (SuperFilesView  *view,
								    GdkEventScroll   *event);

void                super_files_view_freeze_updates                   (SuperFilesView  *view);
void                super_files_view_unfreeze_updates                 (SuperFilesView  *view);
gboolean            super_files_view_get_is_renaming                  (SuperFilesView  *view);
void                super_files_view_set_is_renaming                  (SuperFilesView  *view,
								    gboolean       renaming);

/* Type-to-filter */
void                super_files_view_set_filter_text                  (SuperFilesView  *view,
                                                                    const char    *text);
void                super_files_view_clear_filter                     (SuperFilesView  *view);
gboolean            super_files_view_get_filter_active                (SuperFilesView  *view);
const char         *super_files_view_get_filter_text                  (SuperFilesView  *view);
gint                super_files_view_get_filter_match                 (SuperFilesView  *view,
                                                                    SuperFilesFile  *file);
gboolean            super_files_view_activate_filter                  (SuperFilesView  *view,
                                                                    GdkEventKey   *event);
void                super_files_view_set_filter_key_widget            (SuperFilesView  *view,
                                                                    GtkWidget     *widget);
void                super_files_view_set_filter_bar                   (SuperFilesView  *view,
                                                                    SuperFilesFilterBar *filter_bar);
gboolean            super_files_view_get_filter_has_preedit           (SuperFilesView  *view);
void                super_files_view_flush_filter_for_key             (SuperFilesView  *view,
                                                                    GdkEventKey   *event);
void                super_files_view_add_subdirectory                (SuperFilesView  *view,
								   SuperFilesDirectory*directory);
void                super_files_view_remove_subdirectory             (SuperFilesView  *view,
								   SuperFilesDirectory*directory);

gboolean            super_files_view_is_editable                     (SuperFilesView *view);

/* SuperFilesView methods */
const char *      super_files_view_get_view_id                (SuperFilesView      *view);

/* file operations */
char *            super_files_view_get_backing_uri            (SuperFilesView      *view);
void              super_files_view_move_copy_items            (SuperFilesView      *view,
							    const GList       *item_uris,
							    GArray            *relative_item_points,
							    const char        *target_uri,
							    int                copy_action,
							    int                x,
							    int                y);
void              super_files_view_new_file_with_initial_contents (SuperFilesView *view,
								const char *parent_uri,
								const char *filename,
								const char *initial_contents,
								int length,
								GdkPoint *pos);

/* selection handling */
int               super_files_view_get_selection_count        (SuperFilesView      *view);
GList *           super_files_view_get_selection              (SuperFilesView      *view);
GList *           super_files_view_peek_selection             (SuperFilesView      *view);
gint              super_files_view_get_selection_count        (SuperFilesView      *view);
void              super_files_view_set_selection              (SuperFilesView      *view,
							    GList             *selection);


void              super_files_view_load_location              (SuperFilesView      *view,
							    GFile             *location);
void              super_files_view_stop_loading               (SuperFilesView      *view);

char **           super_files_view_get_emblem_names_to_exclude (SuperFilesView     *view);
char *            super_files_view_get_first_visible_file     (SuperFilesView      *view);
void              super_files_view_scroll_to_file             (SuperFilesView      *view,
							    const char        *uri);
char *            super_files_view_get_title                  (SuperFilesView      *view);
gboolean          super_files_view_supports_zooming           (SuperFilesView      *view);
void              super_files_view_bump_zoom_level            (SuperFilesView      *view,
							    int                zoom_increment);
void              super_files_view_zoom_to_level              (SuperFilesView      *view,
							    SuperFilesZoomLevel  level);
void              super_files_view_restore_default_zoom_level (SuperFilesView      *view);
gboolean          super_files_view_can_zoom_in                (SuperFilesView      *view);
gboolean          super_files_view_can_zoom_out               (SuperFilesView      *view);
SuperFilesZoomLevel super_files_view_get_zoom_level             (SuperFilesView      *view);
void              super_files_view_pop_up_location_context_menu (SuperFilesView    *view,
							      GdkEventButton  *event,
							      const char      *location);
void              super_files_view_grab_focus                 (SuperFilesView      *view);
void              super_files_view_update_menus               (SuperFilesView      *view);
void              super_files_view_new_folder                 (SuperFilesView      *view);

#endif /* SUPER_FILES_VIEW_H */
