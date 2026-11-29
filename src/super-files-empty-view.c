/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* fm-empty-view.c - implementation of empty view of directory.

   Copyright (C) 2006 Free Software Foundation, Inc.
   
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

   Authors: Christian Neumair <chris@gnome-de.org>
*/

#include <config.h>

#include "super-files-empty-view.h"

#include "super-files-view.h"
#include "super-files-view-factory.h"

#include <string.h>
#include <libsuper-files-private/super-files-file-utilities.h>
#include <eel/eel-vfs-extensions.h>

struct SuperFilesEmptyViewDetails {
	int number_of_files;
};

static GList *super_files_empty_view_get_selection                   (SuperFilesView   *view);
static GList *super_files_empty_view_get_selection_for_file_transfer (SuperFilesView   *view);
static void   super_files_empty_view_scroll_to_file                  (SuperFilesView      *view,
								   const char        *uri);

G_DEFINE_TYPE (SuperFilesEmptyView, super_files_empty_view, SUPER_FILES_TYPE_VIEW)

static void
super_files_empty_view_add_file (SuperFilesView *view, SuperFilesFile *file, SuperFilesDirectory *directory)
{
	static GTimer *timer = NULL;
	static gdouble cumu = 0, elaps;
	SUPER_FILES_EMPTY_VIEW (view)->details->number_of_files++;
	GdkPixbuf *icon;

	if (!timer) timer = g_timer_new ();

	g_timer_start (timer);
	icon = super_files_file_get_icon_pixbuf (file, super_files_get_icon_size_for_zoom_level (SUPER_FILES_ZOOM_LEVEL_STANDARD), TRUE, 0, SUPER_FILES_FILE_ICON_FLAGS_NONE);

	elaps = g_timer_elapsed (timer, NULL);
	g_timer_stop (timer);

	g_object_unref (icon);
	
	cumu += elaps;
	g_message ("entire loading: %.3f, cumulative %.3f", elaps, cumu);
}


static void
super_files_empty_view_begin_loading (SuperFilesView *view)
{
}

static void
super_files_empty_view_clear (SuperFilesView *view)
{
}


static void
super_files_empty_view_file_changed (SuperFilesView *view, SuperFilesFile *file, SuperFilesDirectory *directory)
{
}

static GList *
super_files_empty_view_get_selection (SuperFilesView *view)
{
	return NULL;
}


static GList *
super_files_empty_view_get_selection_for_file_transfer (SuperFilesView *view)
{
	return NULL;
}

static guint
super_files_empty_view_get_item_count (SuperFilesView *view)
{
	return SUPER_FILES_EMPTY_VIEW (view)->details->number_of_files;
}

static gboolean
super_files_empty_view_is_empty (SuperFilesView *view)
{
	return SUPER_FILES_EMPTY_VIEW (view)->details->number_of_files == 0;
}

static void
super_files_empty_view_end_file_changes (SuperFilesView *view)
{
}

static void
super_files_empty_view_remove_file (SuperFilesView *view, SuperFilesFile *file, SuperFilesDirectory *directory)
{
	SUPER_FILES_EMPTY_VIEW (view)->details->number_of_files--;
	g_assert (SUPER_FILES_EMPTY_VIEW (view)->details->number_of_files >= 0);
}

static void
super_files_empty_view_set_selection (SuperFilesView *view, GList *selection)
{
	super_files_view_notify_selection_changed (view);
}

static void
super_files_empty_view_select_all (SuperFilesView *view)
{
}

static void
super_files_empty_view_reveal_selection (SuperFilesView *view)
{
}

static void
super_files_empty_view_merge_menus (SuperFilesView *view)
{
	SUPER_FILES_VIEW_CLASS (super_files_empty_view_parent_class)->merge_menus (view);
}

static void
super_files_empty_view_update_menus (SuperFilesView *view)
{
	SUPER_FILES_VIEW_CLASS (super_files_empty_view_parent_class)->update_menus (view);
}

/* Reset sort criteria and zoom level to match defaults */
static void
super_files_empty_view_reset_to_defaults (SuperFilesView *view)
{
}

static void
super_files_empty_view_bump_zoom_level (SuperFilesView *view, int zoom_increment)
{
}

static SuperFilesZoomLevel
super_files_empty_view_get_zoom_level (SuperFilesView *view)
{
	return SUPER_FILES_ZOOM_LEVEL_STANDARD;
}

static void
super_files_empty_view_zoom_to_level (SuperFilesView *view,
			    SuperFilesZoomLevel zoom_level)
{
}

static void
super_files_empty_view_restore_default_zoom_level (SuperFilesView *view)
{
}

static gboolean 
super_files_empty_view_can_zoom_in (SuperFilesView *view)
{
	return FALSE;
}

static gboolean 
super_files_empty_view_can_zoom_out (SuperFilesView *view)
{
	return FALSE;
}

static void
super_files_empty_view_start_renaming_file (SuperFilesView *view,
				  SuperFilesFile *file,
				  gboolean select_all)
{
}

static void
super_files_empty_view_click_policy_changed (SuperFilesView *directory_view)
{
}


static int
super_files_empty_view_compare_files (SuperFilesView *view, SuperFilesFile *file1, SuperFilesFile *file2)
{
	if (file1 < file2) {
		return -1;
	}

	if (file1 > file2) {
		return +1;
	}

	return 0;
}

static gboolean
super_files_empty_view_using_manual_layout (SuperFilesView *view)
{
	return FALSE;
}

static void
super_files_empty_view_end_loading (SuperFilesView *view,
			   gboolean all_files_seen)
{
}

static char *
super_files_empty_view_get_first_visible_file (SuperFilesView *view)
{
	return NULL;
}

static void
super_files_empty_view_scroll_to_file (SuperFilesView *view,
			      const char *uri)
{
}

static void
super_files_empty_view_sort_directories_first_changed (SuperFilesView *view)
{
}

static const char *
super_files_empty_view_get_id (SuperFilesView *view)
{
	return SUPER_FILES_EMPTY_VIEW_ID;
}

static void
super_files_empty_view_class_init (SuperFilesEmptyViewClass *class)
{
	SuperFilesViewClass *super_files_view_class;

	g_type_class_add_private (class, sizeof (SuperFilesEmptyViewDetails));

	super_files_view_class = SUPER_FILES_VIEW_CLASS (class);

	super_files_view_class->add_file = super_files_empty_view_add_file;
	super_files_view_class->begin_loading = super_files_empty_view_begin_loading;
	super_files_view_class->bump_zoom_level = super_files_empty_view_bump_zoom_level;
	super_files_view_class->can_zoom_in = super_files_empty_view_can_zoom_in;
	super_files_view_class->can_zoom_out = super_files_empty_view_can_zoom_out;
        super_files_view_class->click_policy_changed = super_files_empty_view_click_policy_changed;
	super_files_view_class->clear = super_files_empty_view_clear;
	super_files_view_class->file_changed = super_files_empty_view_file_changed;
	super_files_view_class->get_selection = super_files_empty_view_get_selection;
	super_files_view_class->get_selection_for_file_transfer = super_files_empty_view_get_selection_for_file_transfer;
	super_files_view_class->get_item_count = super_files_empty_view_get_item_count;
	super_files_view_class->is_empty = super_files_empty_view_is_empty;
	super_files_view_class->remove_file = super_files_empty_view_remove_file;
	super_files_view_class->merge_menus = super_files_empty_view_merge_menus;
	super_files_view_class->update_menus = super_files_empty_view_update_menus;
	super_files_view_class->reset_to_defaults = super_files_empty_view_reset_to_defaults;
	super_files_view_class->restore_default_zoom_level = super_files_empty_view_restore_default_zoom_level;
	super_files_view_class->reveal_selection = super_files_empty_view_reveal_selection;
	super_files_view_class->select_all = super_files_empty_view_select_all;
	super_files_view_class->set_selection = super_files_empty_view_set_selection;
	super_files_view_class->compare_files = super_files_empty_view_compare_files;
	super_files_view_class->sort_directories_first_changed = super_files_empty_view_sort_directories_first_changed;
	super_files_view_class->start_renaming_file = super_files_empty_view_start_renaming_file;
	super_files_view_class->get_zoom_level = super_files_empty_view_get_zoom_level;
	super_files_view_class->zoom_to_level = super_files_empty_view_zoom_to_level;
	super_files_view_class->end_file_changes = super_files_empty_view_end_file_changes;
	super_files_view_class->using_manual_layout = super_files_empty_view_using_manual_layout;
	super_files_view_class->end_loading = super_files_empty_view_end_loading;
	super_files_view_class->get_view_id = super_files_empty_view_get_id;
	super_files_view_class->get_first_visible_file = super_files_empty_view_get_first_visible_file;
	super_files_view_class->scroll_to_file = super_files_empty_view_scroll_to_file;
}

static void
super_files_empty_view_init (SuperFilesEmptyView *empty_view)
{
	empty_view->details = G_TYPE_INSTANCE_GET_PRIVATE (empty_view, SUPER_FILES_TYPE_EMPTY_VIEW,
							   SuperFilesEmptyViewDetails);
}

static SuperFilesView *
super_files_empty_view_create (SuperFilesWindowSlot *slot)
{
	SuperFilesEmptyView *view;

	g_assert (SUPER_FILES_IS_WINDOW_SLOT (slot));

	view = g_object_new (SUPER_FILES_TYPE_EMPTY_VIEW,
			     "window-slot", slot,
			     NULL);

	return SUPER_FILES_VIEW (view);
}

static gboolean
super_files_empty_view_supports_uri (const char *uri,
				  GFileType file_type,
				  const char *mime_type)
{
	if (file_type == G_FILE_TYPE_DIRECTORY) {
		return TRUE;
	}
	if (strcmp (mime_type, SUPER_FILES_SAVED_SEARCH_MIMETYPE) == 0){
		return TRUE;
	}
	if (g_str_has_prefix (uri, "trash:")) {
		return TRUE;
	}
	if (g_str_has_prefix (uri, EEL_SEARCH_URI)) {
		return TRUE;
	}

	return FALSE;
}

static SuperFilesViewInfo super_files_empty_view = {
	SUPER_FILES_EMPTY_VIEW_ID,
	"Empty",
	"Empty View",
	"_Empty View",
	"The empty view encountered an error.",
	"Display this location with the empty view.",
	super_files_empty_view_create,
	super_files_empty_view_supports_uri
};

void
super_files_empty_view_register (void)
{
	super_files_empty_view.id = super_files_empty_view.id;
	super_files_empty_view.view_combo_label = super_files_empty_view.view_combo_label;
	super_files_empty_view.view_menu_label_with_mnemonic = super_files_empty_view.view_menu_label_with_mnemonic;
	super_files_empty_view.error_label = super_files_empty_view.error_label;
	super_files_empty_view.display_location_label = super_files_empty_view.display_location_label;

	super_files_view_factory_register (&super_files_empty_view);
}
