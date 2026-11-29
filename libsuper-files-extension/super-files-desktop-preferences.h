#ifndef _SUPER_FILES_DESKTOP_PREFERENCES_H_
#define _SUPER_FILES_DESKTOP_PREFERENCES_H_

#include <glib-object.h>
#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_DESKTOP_PREFERENCES (super_files_desktop_preferences_get_type ())

G_DECLARE_FINAL_TYPE (SuperFilesDesktopPreferences, super_files_desktop_preferences, SUPER_FILES, DESKTOP_PREFERENCES, GtkBin)

SuperFilesDesktopPreferences *super_files_desktop_preferences_new (void);

G_END_DECLS

#endif /* _SUPER_FILES_DESKTOP_PREFERENCES_H_ */