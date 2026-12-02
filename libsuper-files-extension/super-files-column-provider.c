/*
 *  super-files-column-provider.c - Interface for Super Files extensions
 *                               that provide column specifications.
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

#include <config.h>
#include "super-files-column-provider.h"

#include <glib-object.h>

G_DEFINE_INTERFACE (SuperFilesColumnProvider, super_files_column_provider, G_TYPE_OBJECT)

/**
 * SECTION:super-files-column-provider
 * @Title: SuperFilesColumnProvider
 * @Short_description: An interface to provide additional Super Files list view columns.
 *
 * This allows additional columns to be shown in the list view.  This interface
 * generally needs to be used in tandem with a #SuperFilesInfoProvider, to feed file
 * info back to populate the column(s).
 *
 **/

static void
super_files_column_provider_default_init (SuperFilesColumnProviderInterface *klass)
{
}

/**
 * super_files_column_provider_get_columns:
 * @provider: a #SuperFilesColumnProvider
 *
 * Returns: (element-type SuperFilesColumn) (transfer full): the provided #SuperFilesColumn objects
 **/
GList *
super_files_column_provider_get_columns (SuperFilesColumnProvider *provider)
{
	g_return_val_if_fail (SUPER_FILES_IS_COLUMN_PROVIDER (provider), NULL);
	g_return_val_if_fail (SUPER_FILES_COLUMN_PROVIDER_GET_IFACE (provider)->get_columns != NULL, NULL);

	return SUPER_FILES_COLUMN_PROVIDER_GET_IFACE (provider)->get_columns (provider);
}

