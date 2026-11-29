/* super-files-statusbar.h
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

#ifndef SUPER_FILES_STATUSBAR_H
#define SUPER_FILES_STATUSBAR_H

#include <gtk/gtk.h>
#include <gio/gio.h>
#include "super-files-window.h"
#include "super-files-window-slot.h"
#include "super-files-view.h"

typedef struct _SuperFilesStatusBar      SuperFilesStatusBar;
typedef struct _SuperFilesStatusBarClass SuperFilesStatusBarClass;


#define SUPER_FILES_TYPE_STATUS_BAR                 (super_files_status_bar_get_type ())
#define SUPER_FILES_STATUS_BAR(obj)                 (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_STATUS_BAR, SuperFilesStatusBar))
#define SUPER_FILES_STATUS_BAR_CLASS(klass)         (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_STATUS_BAR, SuperFilesStatusBarClass))
#define SUPER_FILES_IS_STATUS_BAR(obj)              (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_STATUS_BAR))
#define SUPER_FILES_IS_STATUS_BAR_CLASS(klass)      (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_STATUS_BAR))
#define SUPER_FILES_STATUS_BAR_GET_CLASS(obj)       (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_STATUS_BAR, SuperFilesStatusBarClass))

#define SUPER_FILES_STATUSBAR_ICON_SIZE_NAME "statusbar-icon"
#define SUPER_FILES_STATUSBAR_ICON_SIZE 11

struct _SuperFilesStatusBar
{
    GtkBox parent;
    SuperFilesWindow *window;
    GtkWidget *real_statusbar;

    GtkWidget *zoom_slider;

    GtkWidget *tree_button;
    GtkWidget *places_button;
    GtkWidget *show_button;
    GtkWidget *hide_button;
    GtkWidget *separator;

    GtkWidget *preview_show_button;
    GtkWidget *preview_hide_button;
};

struct _SuperFilesStatusBarClass
{
    GtkBoxClass parent_class;
};

GType    super_files_status_bar_get_type (void) G_GNUC_CONST;

GtkWidget *super_files_status_bar_new (SuperFilesWindow *window);

GtkWidget *super_files_status_bar_get_real_statusbar (SuperFilesStatusBar *bar);

void       super_files_status_bar_sync_button_states (SuperFilesStatusBar *bar);

void       super_files_status_bar_sync_zoom_widgets (SuperFilesStatusBar *bar);

#endif /* SUPER_FILES_STATUSBAR_H */
