/* Shared custom icon chooser for places and file selections. */
#ifndef SUPER_FILES_ICON_CHOOSER_H
#define SUPER_FILES_ICON_CHOOSER_H

#include <gtk/gtk.h>
#include <libsuper-files-private/super-files-file.h>

char *super_files_choose_icon (GtkWindow *parent);
void super_files_set_custom_icon (SuperFilesFile *file, const char *icon);

#endif
