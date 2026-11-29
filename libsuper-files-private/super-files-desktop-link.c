/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   super-files-desktop-link.c: Class that handles the links on the desktop
    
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

#include <config.h>
#include "super-files-desktop-link.h"
#include "super-files-desktop-link-monitor.h"
#include "super-files-desktop-icon-file.h"
#include "super-files-directory-private.h"
#include "super-files-desktop-directory.h"
#include "super-files-icon-names.h"
#include <glib/gi18n.h>
#include <gio/gio.h>
#include <libsuper-files-private/super-files-file-utilities.h>
#include <libsuper-files-private/super-files-trash-monitor.h>
#include <libsuper-files-private/super-files-global-preferences.h>
#include <string.h>

struct SuperFilesDesktopLinkDetails {
	SuperFilesDesktopLinkType type;
        char *filename;
	char *display_name;
	GFile *activation_location;
	GIcon *icon;

	SuperFilesDesktopIconFile *icon_file;
	
	GObject *signal_handler_obj;
	gulong signal_handler;

	/* Just for mount icons: */
	GMount *mount;
};

G_DEFINE_TYPE(SuperFilesDesktopLink, super_files_desktop_link, G_TYPE_OBJECT)

static void
create_icon_file (SuperFilesDesktopLink *link)
{
	link->details->icon_file = super_files_desktop_icon_file_new (link);
}

static void
super_files_desktop_link_changed (SuperFilesDesktopLink *link)
{
	if (link->details->icon_file != NULL) {
		super_files_desktop_icon_file_update (link->details->icon_file);
	}
}

static void
mount_changed_callback (GMount *mount, SuperFilesDesktopLink *link)
{
	g_free (link->details->display_name);
	if (link->details->activation_location) {
		g_object_unref (link->details->activation_location);
	}
	if (link->details->icon) {
		g_object_unref (link->details->icon);
	}
	
	link->details->display_name = g_mount_get_name (mount);
	link->details->activation_location = g_mount_get_default_location (mount);
	link->details->icon = g_mount_get_icon (mount);
	
	super_files_desktop_link_changed (link);
}

static void
trash_state_changed_callback (SuperFilesTrashMonitor *trash_monitor,
			      gboolean state,
			      gpointer callback_data)
{
	SuperFilesDesktopLink *link;

	link = SUPER_FILES_DESKTOP_LINK (callback_data);
	g_assert (link->details->type == SUPER_FILES_DESKTOP_LINK_TRASH);

	if (link->details->icon) {
		g_object_unref (link->details->icon);
	}
	link->details->icon = super_files_trash_monitor_get_icon ();

	super_files_desktop_link_changed (link);
}

SuperFilesDesktopLink *
super_files_desktop_link_new (SuperFilesDesktopLinkType type)
{
	SuperFilesDesktopLink *link;

	link = SUPER_FILES_DESKTOP_LINK (g_object_new (SUPER_FILES_TYPE_DESKTOP_LINK, NULL));

	link->details->type = type;
	switch (type) {
	case SUPER_FILES_DESKTOP_LINK_HOME:
		link->details->filename = g_strdup ("home");
		link->details->display_name = g_strdup (_("Home"));
		link->details->activation_location = g_file_new_for_path (g_get_home_dir ());
		link->details->icon = g_themed_icon_new (SUPER_FILES_ICON_HOME);
		
		break;

	case SUPER_FILES_DESKTOP_LINK_COMPUTER:
		link->details->filename = g_strdup ("computer");
		link->details->display_name = g_strdup (_("Computer"));
		link->details->activation_location = g_file_new_for_uri ("computer:///");
		/* TODO: This might need a different icon: */
		link->details->icon = g_themed_icon_new (SUPER_FILES_ICON_COMPUTER);

		break;

	case SUPER_FILES_DESKTOP_LINK_TRASH:
		link->details->filename = g_strdup ("trash");
		link->details->display_name = g_strdup (_("Trash"));
		link->details->activation_location = g_file_new_for_uri (EEL_TRASH_URI);
		link->details->icon = super_files_trash_monitor_get_icon ();

		link->details->signal_handler_obj = G_OBJECT (super_files_trash_monitor_get ());
		g_signal_connect_object (super_files_trash_monitor_get (), "trash_state_changed",
						 G_CALLBACK (trash_state_changed_callback), link, 0);
		break;

	case SUPER_FILES_DESKTOP_LINK_NETWORK:
		link->details->filename = g_strdup ("network");
		link->details->display_name = g_strdup (_("Network"));
		link->details->activation_location = g_file_new_for_uri ("network:///");
		link->details->icon = g_themed_icon_new (SUPER_FILES_ICON_NETWORK);
		
		break;

	default:
	case SUPER_FILES_DESKTOP_LINK_MOUNT:
		g_assert_not_reached();
	}

	create_icon_file (link);

	return link;
}

SuperFilesDesktopLink *
super_files_desktop_link_new_from_mount (GMount *mount)
{
	SuperFilesDesktopLink *link;
	GVolume *volume;
	char *name, *filename;

	link = SUPER_FILES_DESKTOP_LINK (g_object_new (SUPER_FILES_TYPE_DESKTOP_LINK, NULL));

	link->details->type = SUPER_FILES_DESKTOP_LINK_MOUNT;

	link->details->mount = g_object_ref (mount);

	/* We try to use the drive name to get somewhat stable filenames
	   for metadata */
	volume = g_mount_get_volume (mount);
	if (volume != NULL) {
		name = g_volume_get_name (volume);
		g_object_unref (volume);
	} else {
		name = g_mount_get_name (mount);
	}

	/* Replace slashes in name */
	filename = g_strconcat (g_strdelimit (name, "/", '-'), ".volume", NULL);
	link->details->filename =
		super_files_desktop_link_monitor_make_filename_unique (super_files_desktop_link_monitor_get (),
								    filename);
	g_free (filename);
	g_free (name);
	
	link->details->display_name = g_mount_get_name (mount);
	
	link->details->activation_location = g_mount_get_default_location (mount);
	link->details->icon = g_mount_get_icon (mount);
	
	link->details->signal_handler_obj = G_OBJECT (mount);
	link->details->signal_handler =
		g_signal_connect (mount, "changed",
				  G_CALLBACK (mount_changed_callback), link);
	
	create_icon_file (link);

	return link;
}

GMount *
super_files_desktop_link_get_mount (SuperFilesDesktopLink *link)
{
	if (link->details->mount) {
		return g_object_ref (link->details->mount);
	}
	return NULL;
}

SuperFilesDesktopLinkType
super_files_desktop_link_get_link_type (SuperFilesDesktopLink *link)
{
	return link->details->type;
}

SuperFilesFile *
super_files_desktop_link_get_file (SuperFilesDesktopLink *link)
{
    return SUPER_FILES_FILE (link->details->icon_file);
}

char *
super_files_desktop_link_get_file_name (SuperFilesDesktopLink *link)
{
	return g_strdup (link->details->filename);
}

char *
super_files_desktop_link_get_display_name (SuperFilesDesktopLink *link)
{
	return g_strdup (link->details->display_name);
}

GIcon *
super_files_desktop_link_get_icon (SuperFilesDesktopLink *link)
{
	if (link->details->icon != NULL) {
		return g_object_ref (link->details->icon);
	}
	return NULL;
}

GFile *
super_files_desktop_link_get_activation_location (SuperFilesDesktopLink *link)
{
	if (link->details->activation_location) {
		return g_object_ref (link->details->activation_location);
	}
	return NULL;
}

char *
super_files_desktop_link_get_activation_uri (SuperFilesDesktopLink *link)
{
	if (link->details->activation_location) {
		return g_file_get_uri (link->details->activation_location);
	}
	return NULL;
}


gboolean
super_files_desktop_link_get_date (SuperFilesDesktopLink *link,
				SuperFilesDateType     date_type,
				time_t               *date)
{
	return FALSE;
}

gboolean
super_files_desktop_link_can_rename (SuperFilesDesktopLink     *link)
{
	return !(link->details->type == SUPER_FILES_DESKTOP_LINK_HOME ||
		link->details->type == SUPER_FILES_DESKTOP_LINK_TRASH ||
		link->details->type == SUPER_FILES_DESKTOP_LINK_NETWORK ||
		link->details->type == SUPER_FILES_DESKTOP_LINK_COMPUTER ||
        link->details->type == SUPER_FILES_DESKTOP_LINK_MOUNT);
}

gboolean
super_files_desktop_link_rename (SuperFilesDesktopLink     *link,
			      const char              *name)
{
	/* Do we want volume renaming? */
	return TRUE;
}

static void
super_files_desktop_link_init (SuperFilesDesktopLink *link)
{
	link->details = G_TYPE_INSTANCE_GET_PRIVATE (link,
						     SUPER_FILES_TYPE_DESKTOP_LINK,
						     SuperFilesDesktopLinkDetails);
}

static void
desktop_link_finalize (GObject *object)
{
	SuperFilesDesktopLink *link;

	link = SUPER_FILES_DESKTOP_LINK (object);

	if (link->details->signal_handler != 0) {
		g_signal_handler_disconnect (link->details->signal_handler_obj,
					     link->details->signal_handler);
	}

	if (link->details->icon_file != NULL) {
		super_files_desktop_icon_file_remove (link->details->icon_file);
		super_files_file_unref (SUPER_FILES_FILE (link->details->icon_file));
		link->details->icon_file = NULL;
	}

	if (link->details->type == SUPER_FILES_DESKTOP_LINK_MOUNT) {
		g_object_unref (link->details->mount);
	}

	g_free (link->details->filename);
	g_free (link->details->display_name);
	if (link->details->activation_location) {
		g_object_unref (link->details->activation_location);
	}
	if (link->details->icon) {
		g_object_unref (link->details->icon);
	}

	G_OBJECT_CLASS (super_files_desktop_link_parent_class)->finalize (object);
}

static void
super_files_desktop_link_class_init (SuperFilesDesktopLinkClass *klass)
{
	GObjectClass *object_class;

	object_class = G_OBJECT_CLASS (klass);

	object_class->finalize = desktop_link_finalize;

	g_type_class_add_private (object_class, sizeof(SuperFilesDesktopLinkDetails));
}
