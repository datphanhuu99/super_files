/* Shared custom icon chooser for places and file selections. */
#include <config.h>

#include "super-files-icon-chooser.h"

#include <libxapp/xapp-icon-chooser-dialog.h>
#include <libsuper-files-private/super-files-metadata.h>

char *
super_files_choose_icon (GtkWindow *parent)
{
    GtkWidget *dialog;
    char *icon = NULL;

    dialog = GTK_WIDGET (xapp_icon_chooser_dialog_new ());
    g_object_set (dialog, "allow-paths", TRUE, NULL);
    gtk_window_set_transient_for (GTK_WINDOW (dialog), parent);
    gtk_window_set_modal (GTK_WINDOW (dialog), TRUE);

    if (xapp_icon_chooser_dialog_run (XAPP_ICON_CHOOSER_DIALOG (dialog)) == GTK_RESPONSE_OK) {
        icon = xapp_icon_chooser_dialog_get_icon_string (XAPP_ICON_CHOOSER_DIALOG (dialog));
    }

    gtk_widget_destroy (dialog);
    return icon;
}

void
super_files_set_custom_icon (SuperFilesFile *file, const char *icon)
{
    char *uri = NULL;

    if (icon != NULL && g_path_is_absolute (icon)) {
        uri = g_filename_to_uri (icon, NULL, NULL);
        if (uri == NULL) {
            return;
        }
    }

    super_files_file_set_metadata (file, SUPER_FILES_METADATA_KEY_CUSTOM_ICON,
                                  NULL, uri);
    super_files_file_set_metadata (file, SUPER_FILES_METADATA_KEY_CUSTOM_ICON_NAME,
                                  NULL, uri == NULL ? icon : NULL);
    super_files_file_set_metadata (file, SUPER_FILES_METADATA_KEY_ICON_SCALE,
                                  NULL, NULL);
    /* The metadata backend refreshes the cached info and emits changed when
     * the asynchronous write completes, as it does for Properties. */
    g_free (uri);
}
