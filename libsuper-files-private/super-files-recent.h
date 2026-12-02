

#ifndef __SUPER_FILES_RECENT_H__
#define __SUPER_FILES_RECENT_H__

#include <gtk/gtk.h>
#include <libsuper-files-private/super-files-file.h>
#include <gio/gio.h>

void super_files_recent_add_file (SuperFilesFile *file,
			       GAppInfo *application);

#endif
