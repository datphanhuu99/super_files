#ifndef _SUPER_FILES_DESKTOP_OVERLAY_H_
#define _SUPER_FILES_DESKTOP_OVERLAY_H_

#include <glib-object.h>
#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_DESKTOP_OVERLAY (super_files_desktop_overlay_get_type ())

G_DECLARE_FINAL_TYPE (SuperFilesDesktopOverlay, super_files_desktop_overlay, SUPER_FILES, DESKTOP_OVERLAY, GObject)

SuperFilesDesktopOverlay *super_files_desktop_overlay_new (void);
void                super_files_desktop_overlay_show (SuperFilesDesktopOverlay *overlay,
                                               gint                monitor);
void                super_files_desktop_overlay_update_in_place (SuperFilesDesktopOverlay *overlay);
G_END_DECLS

#endif /* _SUPER_FILES_DESKTOP_OVERLAY_H_ */