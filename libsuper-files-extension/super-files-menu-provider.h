/*
 *  super-files-menu-provider.h - Interface for Super Files extensions that
 *                             provide context menu items.
 *
 *  Copyright (C) 2003 Novell, Inc.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 * 
 *  Author:  Dave Camp <dave@ximian.com>
 *
 */

/* This interface is implemented by Super Files extensions that want to
 * add context menu entries to files.  Extensions are called when
 * Super Files constructs the context menu for a file.  They are passed a
 * list of SuperFilesFileInfo objects which holds the current selection */

#ifndef SUPER_FILES_MENU_PROVIDER_H
#define SUPER_FILES_MENU_PROVIDER_H

#include <glib-object.h>
#include <gtk/gtk.h>
#include "super-files-extension-types.h"
#include "super-files-file-info.h"
#include "super-files-menu.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_MENU_PROVIDER           (super_files_menu_provider_get_type ())

G_DECLARE_INTERFACE (SuperFilesMenuProvider, super_files_menu_provider,
                     SUPER_FILES, MENU_PROVIDER,
                     GObject)

typedef SuperFilesMenuProviderInterface SuperFilesMenuProviderIface;

struct _SuperFilesMenuProviderInterface {
	GTypeInterface g_iface;

	GList *(*get_file_items)       (SuperFilesMenuProvider *provider,
					GtkWidget            *window,
					GList                *files);
	GList *(*get_background_items) (SuperFilesMenuProvider *provider,
					GtkWidget            *window,
					SuperFilesFileInfo     *current_folder);
};

/* Interface Functions */
GList                  *super_files_menu_provider_get_file_items       (SuperFilesMenuProvider *provider,
								     GtkWidget            *window,
								     GList                *files);
GList                  *super_files_menu_provider_get_background_items (SuperFilesMenuProvider *provider,
								     GtkWidget            *window,
								     SuperFilesFileInfo     *current_folder);

/* This function emit a signal to inform super-files that its item list has changed. */
void                    super_files_menu_provider_emit_items_updated_signal (SuperFilesMenuProvider *provider);

G_END_DECLS

#endif
