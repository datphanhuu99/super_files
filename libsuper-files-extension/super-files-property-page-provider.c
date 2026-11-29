/*
 *  super-files-property-page-provider.c - Interface for Super Files extensions
 *                                      that provide property pages for 
 *                                      files.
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
#include "super-files-property-page-provider.h"

#include <glib-object.h>

G_DEFINE_INTERFACE (SuperFilesPropertyPageProvider, super_files_property_page_provider, G_TYPE_OBJECT)

/**
 * SECTION:super-files-property-page-provider
 * @Title: SuperFilesPropertyPageProvider
 * @Short_description: Allows additional file property pages to be added.
 *
 * This interface allows you to provide additional property pages for the right-click
 * Properties menu item.  A new widget is requested each time the property page is opened.
 **/

static void
super_files_property_page_provider_default_init (SuperFilesPropertyPageProviderInterface *klass)
{
}

/**
 * super_files_property_page_provider_get_pages:
 * @provider: a #SuperFilesPropertyPageProvider
 * @files: (element-type SuperFilesFileInfo): a #GList of #SuperFilesFileInfo
 *
 * This function is called by Super Files when it wants property page
 * items from the extension.
 *
 * This function is called in the main thread before a property page
 * is shown, so it should return quickly.
 *
 * Returns: (element-type SuperFilesPropertyPage) (transfer full): A #GList of allocated #SuperFilesPropertyPage items.
 */
GList *
super_files_property_page_provider_get_pages (SuperFilesPropertyPageProvider *provider,
					   GList *files)
{
	g_return_val_if_fail (SUPER_FILES_IS_PROPERTY_PAGE_PROVIDER (provider), NULL);
	g_return_val_if_fail (SUPER_FILES_PROPERTY_PAGE_PROVIDER_GET_IFACE (provider)->get_pages != NULL, NULL);

	return SUPER_FILES_PROPERTY_PAGE_PROVIDER_GET_IFACE (provider)->get_pages
		(provider, files);	
}

					       
