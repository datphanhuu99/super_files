/* super-files-editor-pane.h - embedded text editor pane (GtkSourceView)
 *
 * Lives next to the file view inside the window. Loads and saves through
 * GIO, so it works for any location (local, SFTP, MTP...).
 */

#ifndef SUPER_FILES_EDITOR_PANE_H
#define SUPER_FILES_EDITOR_PANE_H

#include <gtk/gtk.h>

#define SUPER_FILES_EDITOR_MAX_SIZE (10 * 1024 * 1024)

#define SUPER_FILES_TYPE_EDITOR_PANE (super_files_editor_pane_get_type())

G_DECLARE_FINAL_TYPE (SuperFilesEditorPane, super_files_editor_pane, SUPER_FILES, EDITOR_PANE, GtkBox)

GtkWidget *super_files_editor_pane_new            (void);

/* Open a file in the pane. Asks first when the current one is modified.
 * Binary files and files over SUPER_FILES_EDITOR_MAX_SIZE are refused. */
void       super_files_editor_pane_open           (SuperFilesEditorPane *pane,
                                                   GFile                *location);
void       super_files_editor_pane_save           (SuperFilesEditorPane *pane);
gboolean   super_files_editor_pane_get_modified   (SuperFilesEditorPane *pane);
GFile     *super_files_editor_pane_get_location   (SuperFilesEditorPane *pane);
GtkTextBuffer *super_files_editor_pane_get_buffer (SuperFilesEditorPane *pane);

/* If modified, asks Save / Discard / Cancel. TRUE when it is fine to
 * discard the document (nothing modified, saved, or discarded). */
gboolean   super_files_editor_pane_confirm_close  (SuperFilesEditorPane *pane);

/* Signal "close-request": the user pressed the close button. */

#endif /* SUPER_FILES_EDITOR_PANE_H */
