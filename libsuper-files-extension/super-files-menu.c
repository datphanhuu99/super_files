/*
 *  super-files-menu.h - Menus exported by SuperFilesMenuProvider objects.
 *
 *  Copyright (C) 2005 Raffaele Sandrini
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
 *  Author:  Raffaele Sandrini <rasa@gmx.ch>
 *
 */

#include <config.h>
#include "super-files-menu.h"
#include "super-files-extension-i18n.h"

#include <glib.h>

typedef struct {
	GList *item_list;
} SuperFilesMenuPrivate;

struct _SuperFilesMenu
{
    GObject parent_class;

    SuperFilesMenuPrivate *priv;
};

G_DEFINE_TYPE_WITH_PRIVATE (SuperFilesMenu, super_files_menu, G_TYPE_OBJECT)

/**
 * SECTION:super-files-menu
 * @Title: SuperFilesMenu
 * @Short_description: A menu added to Super Files's context menus by an extension
 *
 * Menu items and submenus can be added to Super Files's selected item and background
 * context menus by a #SuperFilesMenuProvider.  Separators and embedded widgets are also
 * possible (see #SuperFilesSimpleButton.)
 **/

void
super_files_menu_append_item (SuperFilesMenu *menu, SuperFilesMenuItem *item)
{
	g_return_if_fail (menu != NULL);
	g_return_if_fail (item != NULL);
	
	menu->priv->item_list = g_list_append (menu->priv->item_list, g_object_ref (item));
}

/**
 * super_files_menu_get_items:
 * @menu: a #SuperFilesMenu
 *
 * Returns: (element-type SuperFilesMenuItem) (transfer full): the provided #SuperFilesMenuItem list
 */
GList *
super_files_menu_get_items (SuperFilesMenu *menu)
{
	GList *item_list;

	g_return_val_if_fail (menu != NULL, NULL);
	
	item_list = g_list_copy (menu->priv->item_list);
	g_list_foreach (item_list, (GFunc)g_object_ref, NULL);
	
	return item_list;
}

/**
 * super_files_menu_item_list_free:
 * @item_list: (element-type SuperFilesMenuItem): a list of #SuperFilesMenuItem
 *
 */
void
super_files_menu_item_list_free (GList *item_list)
{
	g_return_if_fail (item_list != NULL);
	
	g_list_foreach (item_list, (GFunc)g_object_unref, NULL);
	g_list_free (item_list);
}

/* Type initialization */

static void
super_files_menu_finalize (GObject *object)
{
	SuperFilesMenu *menu = SUPER_FILES_MENU (object);

	if (menu->priv->item_list) {
        super_files_menu_item_list_free (menu->priv->item_list);
	}

	G_OBJECT_CLASS (super_files_menu_parent_class)->finalize (object);
}

static void
super_files_menu_init (SuperFilesMenu *menu)
{
	menu->priv = G_TYPE_INSTANCE_GET_PRIVATE (menu, SUPER_FILES_TYPE_MENU, SuperFilesMenuPrivate);

    menu->priv->item_list = NULL;
}

static void
super_files_menu_class_init (SuperFilesMenuClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS (klass);
    object_class->finalize = super_files_menu_finalize;
}

/* public constructors */

SuperFilesMenu *
super_files_menu_new (void)
{
	SuperFilesMenu *obj;
	
	obj = SUPER_FILES_MENU (g_object_new (SUPER_FILES_TYPE_MENU, NULL));
	
	return obj;
}
