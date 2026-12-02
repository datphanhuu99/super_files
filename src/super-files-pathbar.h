/* super-files-pathbar.h
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * 
 */

#ifndef SUPER_FILES_PATHBAR_H
#define SUPER_FILES_PATHBAR_H

#include <gtk/gtk.h>
#include <gio/gio.h>

typedef struct _SuperFilesPathBar      SuperFilesPathBar;
typedef struct _SuperFilesPathBarClass SuperFilesPathBarClass;
typedef struct _SuperFilesPathBarDetails SuperFilesPathBarDetails;

#define SUPER_FILES_TYPE_PATH_BAR                 (super_files_path_bar_get_type ())
#define SUPER_FILES_PATH_BAR(obj)                 (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_PATH_BAR, SuperFilesPathBar))
#define SUPER_FILES_PATH_BAR_CLASS(klass)         (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_PATH_BAR, SuperFilesPathBarClass))
#define SUPER_FILES_IS_PATH_BAR(obj)              (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_PATH_BAR))
#define SUPER_FILES_IS_PATH_BAR_CLASS(klass)      (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_PATH_BAR))
#define SUPER_FILES_PATH_BAR_GET_CLASS(obj)       (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_PATH_BAR, SuperFilesPathBarClass))

struct _SuperFilesPathBar
{
	GtkContainer parent;
	
	SuperFilesPathBarDetails *priv;
};

struct _SuperFilesPathBarClass
{
	GtkContainerClass parent_class;

        void (* path_clicked)   (SuperFilesPathBar  *path_bar,
				 GFile             *location);
        void (* path_set)       (SuperFilesPathBar  *path_bar,
				 GFile             *location);
};

GType    super_files_path_bar_get_type (void) G_GNUC_CONST;

gboolean super_files_path_bar_set_path    (SuperFilesPathBar *path_bar, GFile *file);
GFile *  super_files_path_bar_get_path_for_button (SuperFilesPathBar *path_bar,
						GtkWidget       *button);
void     super_files_path_bar_clear_buttons (SuperFilesPathBar *path_bar);

#endif /* SUPER_FILES_PATHBAR_H */
