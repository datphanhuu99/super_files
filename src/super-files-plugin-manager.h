/* super-files-plugin-manager.h */

/*  A GtkWidget that can be inserted into a UI that provides a simple interface for
 *  managing the loading of extensions, actions and scripts
 */

#ifndef __SUPER_FILES_PLUGIN_MANAGER_H__
#define __SUPER_FILES_PLUGIN_MANAGER_H__

#include <glib-object.h>
#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_PLUGIN_MANAGER (super_files_plugin_manager_get_type())

G_DECLARE_FINAL_TYPE (SuperFilesPluginManager, super_files_plugin_manager, SUPER_FILES, PLUGIN_MANAGER, GtkBin)

SuperFilesPluginManager       *super_files_plugin_manager_new                   (void);

G_END_DECLS

#endif /* __SUPER_FILES_PLUGIN_MANAGER_H__ */
