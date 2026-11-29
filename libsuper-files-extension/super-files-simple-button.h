/* super-files-simple-button.h */

#ifndef __SUPER_FILES_SIMPLE_BUTTON_H__
#define __SUPER_FILES_SIMPLE_BUTTON_H__

#include <glib-object.h>
#include <gtk/gtk.h>
#include "super-files-extension-types.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_SIMPLE_BUTTON super_files_simple_button_get_type()

G_DECLARE_FINAL_TYPE (SuperFilesSimpleButton, super_files_simple_button, SUPER_FILES, SIMPLE_BUTTON, GtkButton)

SuperFilesSimpleButton *super_files_simple_button_new (void);
SuperFilesSimpleButton *super_files_simple_button_new_from_icon_name (const gchar *icon_name, int icon_size);
SuperFilesSimpleButton *super_files_simple_button_new_from_stock (const gchar *stock_id, int icon_size);
SuperFilesSimpleButton *super_files_simple_button_new_from_file (const gchar *path, int icon_size);

G_END_DECLS

#endif /* __SUPER_FILES_SIMPLE_BUTTON_H__ */
