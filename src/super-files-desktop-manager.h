/* super-files-desktop-manager.h */

#ifndef _SUPER_FILES_DESKTOP_MANAGER_H
#define _SUPER_FILES_DESKTOP_MANAGER_H

#include <glib-object.h>
#include <gdk/gdk.h>
#include <gtk/gtk.h>

#include "super-files-window.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_DESKTOP_MANAGER super_files_desktop_manager_get_type ()

G_DECLARE_FINAL_TYPE (SuperFilesDesktopManager, super_files_desktop_manager, SUPER_FILES, DESKTOP_MANAGER, GObject)

typedef enum {
    DESKTOP_ARRANGE_VERTICAL,
    DESKTOP_ARRANGE_HORIZONTAL
} SuperFilesDesktopLayoutDirection;

SuperFilesDesktopManager* super_files_desktop_manager_get (void);

gboolean super_files_desktop_manager_has_desktop_windows (SuperFilesDesktopManager *manager);
gboolean super_files_desktop_manager_get_monitor_is_active (SuperFilesDesktopManager *manager,
                                                                   gint  monitor);
gboolean super_files_desktop_manager_get_monitor_is_primary (SuperFilesDesktopManager *manager,
                                                                   gint  monitor);

gboolean super_files_desktop_manager_get_primary_only (SuperFilesDesktopManager *manager);
void     super_files_desktop_manager_get_window_rect_for_monitor (SuperFilesDesktopManager *manager,
                                                           gint                monitor,
                                                           GdkRectangle       *rect);
gboolean super_files_desktop_manager_has_good_workarea_info (SuperFilesDesktopManager *manager);

void     super_files_desktop_manager_get_margins             (SuperFilesDesktopManager *manager,
                                                       gint                monitor,
                                                       gint               *left,
                                                       gint               *right,
                                                       gint               *top,
                                                       gint               *bottom);

GtkWindow *super_files_desktop_manager_get_window_for_monitor  (SuperFilesDesktopManager *manager,
                                                         gint                monitor);
void super_files_desktop_manager_get_overlay_info              (SuperFilesDesktopManager *manager,
                                                         gint                monitor,
                                                         GtkActionGroup    **action_group,
                                                         gint               *h_adjust,
                                                         gint               *v_adjust);
void     super_files_desktop_manager_show_desktop_overlay    (SuperFilesDesktopManager *manager,
                                                       gint                initial_monitor);
gboolean super_files_desktop_manager_get_is_cinnamon         (SuperFilesDesktopManager *manager);

G_END_DECLS

#endif /* _SUPER_FILES_DESKTOP_MANAGER_H */
