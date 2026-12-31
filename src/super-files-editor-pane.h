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

typedef enum {
    SUPER_FILES_EDITOR_PROMPT_CLOSE,       /* closing the pane / window */
    SUPER_FILES_EDITOR_PROMPT_OPEN_OTHER,  /* switching to another file */
    SUPER_FILES_EDITOR_PROMPT_CONFLICT,    /* file changed on disk */
    SUPER_FILES_EDITOR_PROMPT_DELETED      /* file deleted on disk: SAVE = recreate */
} SuperFilesEditorPrompt;

typedef enum {
    SUPER_FILES_EDITOR_CHOICE_SAVE,        /* save (CONFLICT: overwrite) */
    SUPER_FILES_EDITOR_CHOICE_DISCARD,     /* discard (CONFLICT: reload from disk) */
    SUPER_FILES_EDITOR_CHOICE_CANCEL
} SuperFilesEditorChoice;

typedef SuperFilesEditorChoice (*SuperFilesEditorPromptFunc) (SuperFilesEditorPane   *pane,
                                                             SuperFilesEditorPrompt  kind,
                                                             const char             *name,
                                                             gpointer                user_data);

GtkWidget *super_files_editor_pane_new            (void);

/* Replace the default dialog (used by tests) */
void       super_files_editor_pane_set_prompt_func (SuperFilesEditorPane       *pane,
                                                    SuperFilesEditorPromptFunc  func,
                                                    gpointer                    user_data);

/* Open a file in the pane. Asks first when the current one is modified.
 * Binary, non UTF-8 files and files over SUPER_FILES_EDITOR_MAX_SIZE are refused. */
void       super_files_editor_pane_open           (SuperFilesEditorPane *pane,
                                                   GFile                *location);
void       super_files_editor_pane_save           (SuperFilesEditorPane *pane);
gboolean   super_files_editor_pane_get_modified   (SuperFilesEditorPane *pane);
gboolean   super_files_editor_pane_is_busy        (SuperFilesEditorPane *pane);
GFile     *super_files_editor_pane_get_location   (SuperFilesEditorPane *pane);
GtkTextBuffer *super_files_editor_pane_get_buffer (SuperFilesEditorPane *pane);
void       super_files_editor_pane_focus_editor   (SuperFilesEditorPane *pane);
GtkWidget *super_files_editor_pane_get_search   (SuperFilesEditorPane *pane);   /* SuperFilesEditorSearch */

/* If modified, asks Save / Discard / Cancel. TRUE when it is fine to
 * discard the document (nothing modified, saved, or discarded). */
gboolean   super_files_editor_pane_confirm_close  (SuperFilesEditorPane *pane,
                                                   gboolean              opening_other);

/* Signals: "close-request" (close button), "saved" (after a successful save). */

#endif /* SUPER_FILES_EDITOR_PANE_H */
