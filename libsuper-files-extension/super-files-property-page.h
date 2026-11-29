/*
 *  super-files-property-page.h - Property pages exported by
 *                             SuperFilesPropertyProvider objects.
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

#ifndef SUPER_FILES_PROPERTY_PAGE_H
#define SUPER_FILES_PROPERTY_PAGE_H

#include <glib-object.h>
#include <gtk/gtk.h>
#include "super-files-extension-types.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_PROPERTY_PAGE            super_files_property_page_get_type()

G_DECLARE_FINAL_TYPE (SuperFilesPropertyPage, super_files_property_page, SUPER_FILES, PROPERTY_PAGE, GObject)

SuperFilesPropertyPage *super_files_property_page_new       (const char           *name,
                                                GtkWidget            *label,
                                                GtkWidget            *page);

/* SuperFilesPropertyPage has the following properties:
 *   name (string)        - the identifier for the property page
 *   label (widget)       - the user-visible label of the property page
 *   page (widget)        - the property page to display
 */

G_END_DECLS

#endif
