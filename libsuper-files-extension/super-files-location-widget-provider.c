/*
 *  super-files-location-widget-provider.c - Interface for Super Files
                 extensions that provide extra widgets for a location
 *
 *  Copyright (C) 2005 Red Hat, Inc.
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
 *  Author:  Alexander Larsson <alexl@redhat.com>
 *
 */

#include <config.h>
#include "super-files-location-widget-provider.h"

#include <glib-object.h>


G_DEFINE_INTERFACE (SuperFilesLocationWidgetProvider, super_files_location_widget_provider, G_TYPE_OBJECT)

/**
 * SECTION:super-files-location-widget-provider
 * @Title: SuperFilesLocationWidgetProvider
 * @Short_description: Allows a custom widget to be added to a Super Files view.

 * This is an interface to allow the provision of a custom location widget 
 * embedded at the top of the Super Files view.  It receives the current location, and
 * can then determine whether or not the location is appropriate for a widget, and
 * its contents.
 *
 * Be aware that this extension is queried for a new widget any time a view loads a
 * new location, or reloads the current one.
 **/

static void
super_files_location_widget_provider_default_init (SuperFilesLocationWidgetProviderInterface *klass)
{
}

/**
 * super_files_location_widget_provider_get_widget:
 * @provider: a #SuperFilesLocationWidgetProvider
 * @uri: the URI of the location
 * @window: parent #GtkWindow
 *
 * Returns: (transfer none): the location widget for @provider at @uri
 */
GtkWidget *
super_files_location_widget_provider_get_widget (SuperFilesLocationWidgetProvider     *provider,
					      const char                         *uri,
					      GtkWidget                          *window)
{
	g_return_val_if_fail (SUPER_FILES_IS_LOCATION_WIDGET_PROVIDER (provider), NULL);

	return SUPER_FILES_LOCATION_WIDGET_PROVIDER_GET_IFACE (provider)->get_widget
		(provider, uri, window);

}				       
