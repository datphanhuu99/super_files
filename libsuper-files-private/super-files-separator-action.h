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

#ifndef SUPER_FILES_SEPARATOR_ACTION_H
#define SUPER_FILES_SEPARATOR_ACTION_H

#include <gtk/gtk.h>

#define SUPER_FILES_TYPE_SEPARATOR_ACTION super_files_separator_action_get_type()
#define SUPER_FILES_SEPARATOR_ACTION(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_SEPARATOR_ACTION, SuperFilesSeparatorAction))
#define SUPER_FILES_SEPARATOR_ACTION_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_SEPARATOR_ACTION, SuperFilesSeparatorActionClass))
#define SUPER_FILES_IS_SEPARATOR_ACTION(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_SEPARATOR_ACTION))
#define SUPER_FILES_IS_SEPARATOR_ACTION_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_SEPARATOR_ACTION))
#define SUPER_FILES_SEPARATOR_ACTION_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_SEPARATOR_ACTION, SuperFilesSeparatorActionClass))

typedef struct _SuperFilesSeparatorAction SuperFilesSeparatorAction;
typedef struct _SuperFilesSeparatorActionClass SuperFilesSeparatorActionClass;

struct _SuperFilesSeparatorAction {
    GtkAction parent;
};

struct _SuperFilesSeparatorActionClass {
	GtkActionClass parent_class;
};

GType         super_files_separator_action_get_type             (void);
GtkAction    *super_files_separator_action_new                  (const gchar *name);

#endif /* SUPER_FILES_SEPARATOR_ACTION_H */
