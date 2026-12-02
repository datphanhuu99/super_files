/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-
 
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

*/

#ifndef SUPER_FILES_ACTION_MANAGER_H
#define SUPER_FILES_ACTION_MANAGER_H

#include <glib.h>
#include <json-glib/json-glib.h>

#include "super-files-action.h"

#define SUPER_FILES_TYPE_ACTION_MANAGER super_files_action_manager_get_type()

G_DECLARE_FINAL_TYPE (SuperFilesActionManager, super_files_action_manager, SUPER_FILES, ACTION_MANAGER, GObject)

typedef void (* SuperFilesActionManagerIterFunc) (SuperFilesActionManager    *manager,
                                            GtkAction            *action,
                                            GtkUIManagerItemType  type,
                                            const gchar          *path,
                                            const gchar          *accelerator,
                                            gpointer              user_data);

SuperFilesActionManager   * super_files_action_manager_new                       (void);
GList               * super_files_action_manager_list_actions              (SuperFilesActionManager *action_manager);
JsonReader          * super_files_action_manager_get_layout_reader         (SuperFilesActionManager *action_manager);
gchar               * super_files_action_manager_get_system_directory_path (const gchar *data_dir);
gchar               * super_files_action_manager_get_user_directory_path   (void);
SuperFilesAction          * super_files_action_manager_get_action                (SuperFilesActionManager *action_manager,
                                                                     const gchar       *uuid);
void                  super_files_action_manager_iterate_actions           (SuperFilesActionManager                *action_manager,
                                                                     SuperFilesActionManagerIterFunc         callback,
                                                                     gpointer                          user_data);
void                  super_files_action_manager_update_action_states      (SuperFilesActionManager *action_manager,
                                                                     GtkActionGroup    *action_group,
                                                                     GList             *selection,
                                                                     SuperFilesFile          *parent,
                                                                     gboolean           for_places,
                                                                     gboolean           for_accelerators,
                                                                     GtkWindow         *window);

void                  super_files_action_manager_add_action_ui             (SuperFilesActionManager   *manager,
                                                                     GtkUIManager        *ui_manager,
                                                                     GtkAction           *action,
                                                                     const gchar         *action_path,
                                                                     const gchar         *accelerator,
                                                                     GtkActionGroup      *action_group,
                                                                     guint                merge_id,
                                                                     const gchar        **placeholder_paths,
                                                                     GtkUIManagerItemType type,
                                                                     GCallback            activate_callback,
                                                                     gpointer             user_data);

#endif /* SUPER_FILES_ACTION_MANAGER_H */

