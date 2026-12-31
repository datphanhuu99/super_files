/* super-files-editor-pane.h - embedded text editor pane (GtkSourceView)
 *
 * Lives next to the file view inside the window. Loads and saves through
 * GIO, so it works for any location (local, SFTP, MTP...).
 */

#ifndef SUPER_FILES_EDITOR_PANE_H
#define SUPER_FILES_EDITOR_PANE_H

#include <gtk/gtk.h>
#include "super-files-editor-multicursor.h"

#define SUPER_FILES_EDITOR_MAX_SIZE (10 * 1024 * 1024)

#define SUPER_FILES_TYPE_EDITOR_PANE (super_files_editor_pane_get_type())

G_DECLARE_FINAL_TYPE (SuperFilesEditorPane, super_files_editor_pane, SUPER_FILES, EDITOR_PANE, GtkBox)

typedef enum {
    SUPER_FILES_EDITOR_PROMPT_CLOSE,       /* closing one tab (name = its file) */
    SUPER_FILES_EDITOR_PROMPT_CLOSE_ALL,   /* closing pane/window with several unsaved tabs (name = names, one per line) */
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

/* Open a file in a tab: an already open file just gets its tab selected.
 * Binary, non UTF-8 files and files over SUPER_FILES_EDITOR_MAX_SIZE are refused (the tab shows why). */
void       super_files_editor_pane_open           (SuperFilesEditorPane *pane,
                                                   GFile                *location);
/* The functions below act on the current tab */
void       super_files_editor_pane_save           (SuperFilesEditorPane *pane);
gboolean   super_files_editor_pane_get_modified   (SuperFilesEditorPane *pane);
gboolean   super_files_editor_pane_is_busy        (SuperFilesEditorPane *pane);
GFile     *super_files_editor_pane_get_location   (SuperFilesEditorPane *pane);
GtkTextBuffer *super_files_editor_pane_get_buffer (SuperFilesEditorPane *pane);
void       super_files_editor_pane_focus_editor   (SuperFilesEditorPane *pane);
GtkWidget *super_files_editor_pane_get_search   (SuperFilesEditorPane *pane);   /* SuperFilesEditorSearch */

/* Minimap next to every view (Ctrl+Shift+M); "minimap-changed" tells the window to save it */
void       super_files_editor_pane_set_minimap    (SuperFilesEditorPane *pane, gboolean show);
gboolean   super_files_editor_pane_get_minimap    (SuperFilesEditorPane *pane);
/* Multi-cursor of the current tab (NULL when there is none) */
SuperFilesEditorMulticursor *super_files_editor_pane_get_multicursor (SuperFilesEditorPane *pane);

/* Tabs */
int        super_files_editor_pane_get_n_tabs     (SuperFilesEditorPane *pane);
int        super_files_editor_pane_get_current_tab (SuperFilesEditorPane *pane);
void       super_files_editor_pane_set_current_tab (SuperFilesEditorPane *pane, int n);
GtkTextBuffer *super_files_editor_pane_get_tab_buffer (SuperFilesEditorPane *pane, int n);
const char *super_files_editor_pane_get_tab_title (SuperFilesEditorPane *pane, int n);
void       super_files_editor_pane_next_tab       (SuperFilesEditorPane *pane, gboolean forward);
/* Close tab n after asking when it has unsaved changes. TRUE when closed. The last tab closed
 * emits "close-request" so the window hides the pane. */
gboolean   super_files_editor_pane_close_tab      (SuperFilesEditorPane *pane, int n);

/* Current tab only: asks Save / Close without Saving / Cancel if modified. */
gboolean   super_files_editor_pane_confirm_close  (SuperFilesEditorPane *pane);
/* Every tab: ONE question listing all unsaved files (Save All / Close without Saving / Cancel). */
gboolean   super_files_editor_pane_confirm_close_all (SuperFilesEditorPane *pane);
/* Drop all tabs (call after confirm_close_all returned TRUE) */
void       super_files_editor_pane_close_all      (SuperFilesEditorPane *pane);

/* Signals: "close-request" (close button / last tab closed), "saved" (after a successful save),
 * "message" (string: a file was refused, the window shows it in the status bar). */

#endif /* SUPER_FILES_EDITOR_PANE_H */
