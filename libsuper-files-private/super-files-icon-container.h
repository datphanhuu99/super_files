/* -*- Mode: C; indent-tabs-mode: f; c-basic-offset: 4; tab-width: 4 -*- */

/* gnome-icon-container.h - Icon container widget.

   Copyright (C) 1999, 2000 Free Software Foundation
   Copyright (C) 2000 Eazel, Inc.

   The Gnome Library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public License as
   published by the Free Software Foundation; either version 2 of the
   License, or (at your option) any later version.

   The Gnome Library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with the Gnome Library; see the file COPYING.LIB.  If not,
   write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
   Boston, MA 02110-1335, USA.

   Authors: Ettore Perazzoli <ettore@gnu.org>, Darin Adler <darin@bentspoon.com>
*/

#ifndef SUPER_FILES_ICON_CONTAINER_H
#define SUPER_FILES_ICON_CONTAINER_H

#include <eel/eel-canvas.h>
#include <libsuper-files-private/super-files-icon-info.h>
#include <libsuper-files-private/super-files-icon.h>

#define SUPER_FILES_TYPE_ICON_CONTAINER super_files_icon_container_get_type()
#define SUPER_FILES_ICON_CONTAINER(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_ICON_CONTAINER, SuperFilesIconContainer))
#define SUPER_FILES_ICON_CONTAINER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_ICON_CONTAINER, SuperFilesIconContainerClass))
#define SUPER_FILES_IS_ICON_CONTAINER(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_ICON_CONTAINER))
#define SUPER_FILES_IS_ICON_CONTAINER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_ICON_CONTAINER))
#define SUPER_FILES_ICON_CONTAINER_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_ICON_CONTAINER, SuperFilesIconContainerClass))

/* Initial unpositioned icon value */
#define ICON_UNPOSITIONED_VALUE -1

typedef struct {
	int x;
	int y;
	double scale;
    int monitor;
} SuperFilesIconPosition;

typedef enum {
	SUPER_FILES_ICON_LAYOUT_L_R_T_B,
	SUPER_FILES_ICON_LAYOUT_R_L_T_B,
	SUPER_FILES_ICON_LAYOUT_T_B_L_R,
	SUPER_FILES_ICON_LAYOUT_T_B_R_L
} SuperFilesIconLayoutMode;

typedef enum {
	SUPER_FILES_ICON_LABEL_POSITION_UNDER,
	SUPER_FILES_ICON_LABEL_POSITION_BESIDE
} SuperFilesIconLabelPosition;

#define	SUPER_FILES_ICON_CONTAINER_TYPESELECT_FLUSH_DELAY 1000000

typedef struct SuperFilesIconContainerDetails SuperFilesIconContainerDetails;

typedef struct {
	EelCanvas canvas;
	SuperFilesIconContainerDetails *details;
} SuperFilesIconContainer;

typedef struct {
	EelCanvasClass parent_slot;
    gboolean is_grid_container;

	/* Operations on the container. */
	int          (* button_press) 	          (SuperFilesIconContainer *container,
						   GdkEventButton *event);
	void         (* context_click_background) (SuperFilesIconContainer *container,
						   GdkEventButton *event);
	void         (* middle_click) 		  (SuperFilesIconContainer *container,
						   GdkEventButton *event);

	/* Operations on icons. */
	void         (* activate)	  	  (SuperFilesIconContainer *container,
						   SuperFilesIconData *data);
	void         (* activate_alternate)       (SuperFilesIconContainer *container,
						   SuperFilesIconData *data);
	void         (* activate_previewer)       (SuperFilesIconContainer *container,
						   GList *files,
						   GArray *locations);
	void         (* context_click_selection)  (SuperFilesIconContainer *container,
						   GdkEventButton *event);
	void	     (* move_copy_items)	  (SuperFilesIconContainer *container,
						   const GList *item_uris,
						   GdkPoint *relative_item_points,
						   const char *target_uri,
						   GdkDragAction action,
						   int x,
						   int y);
	void	     (* handle_netscape_url)	  (SuperFilesIconContainer *container,
						   const char *url,
						   const char *target_uri,
						   GdkDragAction action,
						   int x,
						   int y);
	void	     (* handle_uri_list)    	  (SuperFilesIconContainer *container,
						   const char *uri_list,
						   const char *target_uri,
						   GdkDragAction action,
						   int x,
						   int y);
	void	     (* handle_text)		  (SuperFilesIconContainer *container,
						   const char *text,
						   const char *target_uri,
						   GdkDragAction action,
						   int x,
						   int y);
	void	     (* handle_raw)		  (SuperFilesIconContainer *container,
						   char *raw_data,
						   int length,
						   const char *target_uri,
						   const char *direct_save_uri,
						   GdkDragAction action,
						   int x,
						   int y);

	/* Queries on the container for subclass/client.
	 * These must be implemented. The default "do nothing" is not good enough.
	 */
	char *	     (* get_container_uri)	  (SuperFilesIconContainer *container);

	/* Queries on icons for subclass/client.
	 * These must be implemented. The default "do nothing" is not
	 * good enough, these are _not_ signals.
	 */
	SuperFilesIconInfo *(* get_icon_images)     (SuperFilesIconContainer *container,
						   SuperFilesIconData *data,
						   int icon_size,
						   gboolean for_drag_accept,
						   gboolean *has_window_open,
                           gboolean visible);
	void         (* get_icon_text)            (SuperFilesIconContainer *container,
						   SuperFilesIconData *data,
						   char **editable_text,
						   char **additional_text,
                           gboolean *pinned,
                           gboolean *fav_unavailable,
						   gboolean include_invisible);
    void         (* update_icon)              (SuperFilesIconContainer *container,
                                               SuperFilesIcon          *icon,
                                               gboolean           visible);
	char *       (* get_icon_description)     (SuperFilesIconContainer *container,
						   SuperFilesIconData *data);
	int          (* compare_icons)            (SuperFilesIconContainer *container,
						   SuperFilesIconData *icon_a,
						   SuperFilesIconData *icon_b);
	void         (* freeze_updates)           (SuperFilesIconContainer *container);
	void         (* unfreeze_updates)         (SuperFilesIconContainer *container);

    gint         (* get_max_layout_lines_for_pango) (SuperFilesIconContainer *container);
    gint         (* get_max_layout_lines)           (SuperFilesIconContainer *container);
    gint         (* get_additional_text_line_count) (SuperFilesIconContainer *container);

	/* Queries on icons for subclass/client.
	 * These must be implemented => These are signals !
	 * The default "do nothing" is not good enough.
	 */
	gboolean     (* can_accept_item)	  (SuperFilesIconContainer *container,
						   SuperFilesIconData *target,
						   const char *item_uri);
	char *       (* get_icon_uri)             (SuperFilesIconContainer *container,
						   SuperFilesIconData *data);
	char *       (* get_icon_drop_target_uri) (SuperFilesIconContainer *container,
						   SuperFilesIconData *data);

	/* If icon data is NULL, the layout timestamp of the container should be retrieved.
	 * That is the time when the container displayed a fully loaded directory with
	 * all icon positions assigned.
	 *
	 * If icon data is not NULL, the position timestamp of the icon should be retrieved.
	 * That is the time when the file (i.e. icon data payload) was last displayed in a
	 * fully loaded directory with all icon positions assigned.
	 */
	gboolean     (* get_stored_layout_timestamp) (SuperFilesIconContainer *container,
						      SuperFilesIconData *data,
						      time_t *time);
	/* If icon data is NULL, the layout timestamp of the container should be stored.
	 * If icon data is not NULL, the position timestamp of the container should be stored.
	 */
	gboolean     (* store_layout_timestamp) (SuperFilesIconContainer *container,
						 SuperFilesIconData *data,
						 const time_t *time);

    void         (*lay_down_icons) (SuperFilesIconContainer *container, GList *icons, double start_y);
    void         (*icon_set_position) (SuperFilesIconContainer *container, SuperFilesIcon *icon, double x, double y);
    void         (*move_icon) (SuperFilesIconContainer *container, SuperFilesIcon *icon, int x, int y,
                               double scale, gboolean raise, gboolean snap, gboolean update_position);
    void         (*align_icons) (SuperFilesIconContainer *container);
    void         (*finish_adding_new_icons) (SuperFilesIconContainer *container);
    void         (*reload_icon_positions) (SuperFilesIconContainer *container);
    void         (*icon_get_bounding_box) (SuperFilesIcon *icon,
                                           int *x1_return, int *y1_return,
                                           int *x2_return, int *y2_return,
                                           SuperFilesIconCanvasItemBoundsUsage usage);
    void         (*set_zoom_level)        (SuperFilesIconContainer *container, gint new_level);
	/* Notifications for the whole container. */
	void	     (* band_select_started)	  (SuperFilesIconContainer *container);
	void	     (* band_select_ended)	  (SuperFilesIconContainer *container);
	void         (* selection_changed) 	  (SuperFilesIconContainer *container);
	void         (* layout_changed)           (SuperFilesIconContainer *container);

	/* Notifications for icons. */
	void         (* icon_position_changed)    (SuperFilesIconContainer *container,
						   SuperFilesIconData *data,
						   const SuperFilesIconPosition *position);
	void         (* icon_rename_started)      (SuperFilesIconContainer *container,
						   GtkWidget *renaming_widget);
	void         (* icon_rename_ended)        (SuperFilesIconContainer *container,
						   SuperFilesIconData *data,
						   const char *text);
	void	     (* icon_stretch_started)     (SuperFilesIconContainer *container,
						   SuperFilesIconData *data);
	void	     (* icon_stretch_ended)       (SuperFilesIconContainer *container,
						   SuperFilesIconData *data);
	int	     (* preview)		  (SuperFilesIconContainer *container,
						   SuperFilesIconData *data,
						   gboolean start_flag);
        void         (* icon_added)               (SuperFilesIconContainer *container,
                                                   SuperFilesIconData *data);
        void         (* icon_removed)             (SuperFilesIconContainer *container,
                                                   SuperFilesIconData *data);
        void         (* cleared)                  (SuperFilesIconContainer *container);
	gboolean     (* start_interactive_search) (SuperFilesIconContainer *container);
} SuperFilesIconContainerClass;

/* GtkObject */
GType             super_files_icon_container_get_type                      (void);
GtkWidget *       super_files_icon_container_new                           (void);


/* adding, removing, and managing icons */
void              super_files_icon_container_clear                         (SuperFilesIconContainer  *view);
gboolean          super_files_icon_container_icon_is_new_for_monitor       (SuperFilesIconContainer *container,
                                                                     SuperFilesIcon          *icon,
                                                                     gint               current_monitor);
gboolean          super_files_icon_container_add                           (SuperFilesIconContainer  *view,
									 SuperFilesIconData       *data);
void              super_files_icon_container_layout_now                    (SuperFilesIconContainer *container);
gboolean          super_files_icon_container_remove                        (SuperFilesIconContainer  *view,
									 SuperFilesIconData       *data);
void              super_files_icon_container_for_each                      (SuperFilesIconContainer  *view,
									 SuperFilesIconCallback    callback,
									 gpointer                callback_data);
void              super_files_icon_container_request_update                (SuperFilesIconContainer  *view,
									 SuperFilesIconData       *data);
void              super_files_icon_container_invalidate_labels             (SuperFilesIconContainer  *container);
void              super_files_icon_container_request_update_all            (SuperFilesIconContainer  *container);
void              super_files_icon_container_reveal                        (SuperFilesIconContainer  *container,
									 SuperFilesIconData       *data);
gboolean          super_files_icon_container_is_empty                      (SuperFilesIconContainer  *container);
SuperFilesIconData *super_files_icon_container_get_first_visible_icon        (SuperFilesIconContainer  *container);
void              super_files_icon_container_scroll_to_icon                (SuperFilesIconContainer  *container,
									 SuperFilesIconData       *data);

void              super_files_icon_container_begin_loading                 (SuperFilesIconContainer  *container);
void              super_files_icon_container_end_loading                   (SuperFilesIconContainer  *container,
									 gboolean                all_icons_added);

/* control the layout */
gboolean          super_files_icon_container_is_auto_layout                (SuperFilesIconContainer  *container);
void              super_files_icon_container_set_auto_layout               (SuperFilesIconContainer  *container,
									 gboolean                auto_layout);

gboolean          super_files_icon_container_is_keep_aligned               (SuperFilesIconContainer  *container);
void              super_files_icon_container_set_keep_aligned              (SuperFilesIconContainer  *container,
									 gboolean                keep_aligned);
void              super_files_icon_container_set_layout_mode               (SuperFilesIconContainer  *container,
									 SuperFilesIconLayoutMode  mode);
void              super_files_icon_container_set_horizontal_layout (SuperFilesIconContainer *container,
                                                             gboolean           horizontal);
gboolean          super_files_icon_container_get_horizontal_layout (SuperFilesIconContainer *container);
void              super_files_icon_container_set_grid_adjusts (SuperFilesIconContainer *container,
                                                        gint               h_adjust,
                                                        gint               v_adjust);

void              super_files_icon_container_set_label_position            (SuperFilesIconContainer  *container,
									 SuperFilesIconLabelPosition pos);
void              super_files_icon_container_sort                          (SuperFilesIconContainer  *container);
void              super_files_icon_container_freeze_icon_positions         (SuperFilesIconContainer  *container);

gint               super_files_icon_container_get_max_layout_lines           (SuperFilesIconContainer  *container);
gint               super_files_icon_container_get_max_layout_lines_for_pango (SuperFilesIconContainer  *container);

void              super_files_icon_container_set_highlighted_for_clipboard (SuperFilesIconContainer  *container,
									 GList                  *clipboard_icon_data);

/* operations on all icons */
void              super_files_icon_container_unselect_all                  (SuperFilesIconContainer  *view);
void              super_files_icon_container_select_all                    (SuperFilesIconContainer  *view);
void              super_files_icon_container_select_first                  (SuperFilesIconContainer  *container);


/* operations on the selection */
void              super_files_icon_container_update_selection              (SuperFilesIconContainer *container);
GList     *       super_files_icon_container_get_selection                 (SuperFilesIconContainer  *view);
GList     *       super_files_icon_container_peek_selection                (SuperFilesIconContainer  *view);
gint              super_files_icon_container_get_selection_count           (SuperFilesIconContainer  *container);
void			  super_files_icon_container_invert_selection				(SuperFilesIconContainer  *view);
void              super_files_icon_container_set_selection                 (SuperFilesIconContainer  *view,
									 GList                  *selection);
GArray    *       super_files_icon_container_get_selected_icon_locations   (SuperFilesIconContainer  *view);
gboolean          super_files_icon_container_has_stretch_handles           (SuperFilesIconContainer  *container);
gboolean          super_files_icon_container_is_stretched                  (SuperFilesIconContainer  *container);
void              super_files_icon_container_show_stretch_handles          (SuperFilesIconContainer  *container);
void              super_files_icon_container_unstretch                     (SuperFilesIconContainer  *container);
void              super_files_icon_container_start_renaming_selected_item  (SuperFilesIconContainer  *container,
									 gboolean                select_all);
/* options */
SuperFilesZoomLevel super_files_icon_container_get_zoom_level                (SuperFilesIconContainer  *view);
void              super_files_icon_container_set_zoom_level                (SuperFilesIconContainer  *view,
									 int                     new_zoom_level);
void              super_files_icon_container_set_single_click_mode         (SuperFilesIconContainer  *container,
									 gboolean                single_click_mode);
void              super_files_icon_container_set_click_to_rename_enabled (SuperFilesIconContainer *container,
                                                                             gboolean enabled);
void              super_files_icon_container_enable_linger_selection       (SuperFilesIconContainer  *view,
									 gboolean                enable);
gboolean          super_files_icon_container_get_is_fixed_size             (SuperFilesIconContainer  *container);
void              super_files_icon_container_set_is_fixed_size             (SuperFilesIconContainer  *container,
									 gboolean                is_fixed_size);
gboolean          super_files_icon_container_get_is_desktop                (SuperFilesIconContainer  *container);
void              super_files_icon_container_set_is_desktop                (SuperFilesIconContainer  *container,
									 gboolean                is_desktop);
gboolean          super_files_icon_container_get_show_desktop_tooltips     (SuperFilesIconContainer *container);
void              super_files_icon_container_set_show_desktop_tooltips     (SuperFilesIconContainer *container,
                                                                              gboolean  show_tooltips);
void              super_files_icon_container_set_filter_highlight          (SuperFilesIconContainer  *container,
									 const char             *filter_text);
const char       *super_files_icon_container_get_filter_highlight          (SuperFilesIconContainer  *container);

void              super_files_icon_container_reset_scroll_region           (SuperFilesIconContainer  *container);
void              super_files_icon_container_set_font                      (SuperFilesIconContainer  *container,
									 const char             *font); 
void              super_files_icon_container_set_font_size_table           (SuperFilesIconContainer  *container,
									 const int               font_size_table[SUPER_FILES_ZOOM_LEVEL_LARGEST + 1]);
void              super_files_icon_container_set_margins                   (SuperFilesIconContainer  *container,
									 int                     left_margin,
									 int                     right_margin,
									 int                     top_margin,
									 int                     bottom_margin);
void              super_files_icon_container_set_use_drop_shadows          (SuperFilesIconContainer  *container,
									 gboolean                use_drop_shadows);
char*             super_files_icon_container_get_icon_description          (SuperFilesIconContainer  *container,
                                                                         SuperFilesIconData       *data);
gboolean          super_files_icon_container_get_allow_moves               (SuperFilesIconContainer  *container);
void              super_files_icon_container_set_allow_moves               (SuperFilesIconContainer  *container,
									 gboolean                allow_moves);
void		  super_files_icon_container_set_forced_icon_size		(SuperFilesIconContainer  *container,
									 int                     forced_icon_size);
void		  super_files_icon_container_set_all_columns_same_width	(SuperFilesIconContainer  *container,
									 gboolean                all_columns_same_width);

gboolean	  super_files_icon_container_is_layout_rtl			(SuperFilesIconContainer  *container);
gboolean	  super_files_icon_container_is_layout_vertical		(SuperFilesIconContainer  *container);

gboolean          super_files_icon_container_get_store_layout_timestamps   (SuperFilesIconContainer  *container);
void              super_files_icon_container_set_store_layout_timestamps   (SuperFilesIconContainer  *container,
									 gboolean                store_layout);

void              super_files_icon_container_widget_to_file_operation_position (SuperFilesIconContainer *container,
									     GdkPoint              *position);

void         super_files_icon_container_setup_tooltip_preference_callback (SuperFilesIconContainer *container);
void         super_files_icon_container_update_tooltip_text (SuperFilesIconContainer  *container,
                                                      SuperFilesIconCanvasItem *item);
gint         super_files_icon_container_get_additional_text_line_count (SuperFilesIconContainer *container);
void         super_files_icon_container_set_ok_to_load_deferred_attrs (SuperFilesIconContainer *container,
                                                                gboolean           ok);
#endif /* SUPER_FILES_ICON_CONTAINER_H */
