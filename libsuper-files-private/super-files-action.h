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

#ifndef SUPER_FILES_ACTION_H
#define SUPER_FILES_ACTION_H

#include <gtk/gtk.h>
#include <glib.h>
#include "super-files-file.h"

// GtkAction were deprecated before auto-free functionality was added.
G_DEFINE_AUTOPTR_CLEANUP_FUNC (GtkAction, g_object_unref)

#define SUPER_FILES_TYPE_ACTION super_files_action_get_type()
G_DECLARE_FINAL_TYPE (SuperFilesAction, super_files_action, SUPER_FILES, ACTION, GtkAction)

struct _SuperFilesAction {
    GtkAction parent_instance;

    gchar *uuid; // basename of key_file_path
    gchar *key_file_path;
    gchar *parent_dir;
    gboolean has_accel;
};

struct _SuperFilesActionClass {
    GtkActionClass parent_class;
};

SuperFilesAction   *super_files_action_new                  (const gchar *name, const gchar *path);
void          super_files_action_activate             (SuperFilesAction *action, GList *selection, SuperFilesFile *parent, GtkWindow *window);

const gchar  *super_files_action_get_orig_label       (SuperFilesAction *action);
const gchar  *super_files_action_get_orig_tt          (SuperFilesAction *action);
gchar        *super_files_action_get_label            (SuperFilesAction *action, GList *selection, SuperFilesFile *parent, GtkWindow *window);
gchar        *super_files_action_get_tt               (SuperFilesAction *action, GList *selection, SuperFilesFile *parent, GtkWindow *window);
void          super_files_action_update_display_state (SuperFilesAction *action, GList *selection, SuperFilesFile *parent, gboolean for_places, GtkWindow *window);

// Layout model overrides
void          super_files_action_override_label       (SuperFilesAction *action, const gchar *label);
void          super_files_action_override_icon        (SuperFilesAction *action, const gchar *icon_name);
#endif /* SUPER_FILES_ACTION_H */
