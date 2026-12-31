/* super-files-editor-multicursor.h - multiple cursors for a GtkSourceView
 *
 * GtkSourceView 4 has no multi-cursor support, so this module adds it: extra
 * cursors are pairs of GtkTextMarks (insert + selection bound) drawn over the
 * text. The primary cursor is the buffer's own. Every edit that touches several
 * cursors runs in ONE user action, so a single undo reverts all of it.
 */

#ifndef SUPER_FILES_EDITOR_MULTICURSOR_H
#define SUPER_FILES_EDITOR_MULTICURSOR_H

#include <gtk/gtk.h>
#include <gtksourceview/gtksource.h>

#define SUPER_FILES_TYPE_EDITOR_MULTICURSOR (super_files_editor_multicursor_get_type())

G_DECLARE_FINAL_TYPE (SuperFilesEditorMulticursor, super_files_editor_multicursor, SUPER_FILES, EDITOR_MULTICURSOR, GObject)

typedef enum {
    SUPER_FILES_MC_MOVE_LEFT,
    SUPER_FILES_MC_MOVE_RIGHT,
    SUPER_FILES_MC_MOVE_HOME,
    SUPER_FILES_MC_MOVE_END,
    SUPER_FILES_MC_MOVE_UP,
    SUPER_FILES_MC_MOVE_DOWN
} SuperFilesMulticursorMove;

SuperFilesEditorMulticursor *super_files_editor_multicursor_new (GtkSourceView *view);

/* Number of cursors including the primary one (1 = no extra cursor) */
guint    super_files_editor_multicursor_get_n_cursors (SuperFilesEditorMulticursor *mc);
void     super_files_editor_multicursor_clear         (SuperFilesEditorMulticursor *mc);   /* back to one cursor */
void     super_files_editor_multicursor_add_at        (SuperFilesEditorMulticursor *mc, const GtkTextIter *where);
/* Ctrl+D: first time selects the word under the cursor, then adds the next occurrence */
gboolean super_files_editor_multicursor_select_next   (SuperFilesEditorMulticursor *mc);
/* Alt+Shift+Up/Down: add a cursor on the line above / below the last one, same column when possible */
gboolean super_files_editor_multicursor_add_line      (SuperFilesEditorMulticursor *mc, gboolean down);

/* Editing, applied to every cursor in one user action (no-ops when the view is not editable) */
void     super_files_editor_multicursor_insert_text   (SuperFilesEditorMulticursor *mc, const char *text);
void     super_files_editor_multicursor_backspace     (SuperFilesEditorMulticursor *mc);
void     super_files_editor_multicursor_delete        (SuperFilesEditorMulticursor *mc);
void     super_files_editor_multicursor_newline       (SuperFilesEditorMulticursor *mc);
/* Move every cursor; extend = Shift held: keep each selection anchor and grow the selections */
void     super_files_editor_multicursor_move          (SuperFilesEditorMulticursor *mc, SuperFilesMulticursorMove how, gboolean extend);
/* Paste: when the text has as many lines as there are cursors, each cursor gets one line (like Sublime),
 * otherwise every cursor gets the whole text */
void     super_files_editor_multicursor_paste_text    (SuperFilesEditorMulticursor *mc, const char *text);
/* All selections, in document order, joined by newlines (NULL when nothing is selected) */
char    *super_files_editor_multicursor_get_selected_text (SuperFilesEditorMulticursor *mc);

/* Event hooks: return TRUE when the event was consumed */
gboolean super_files_editor_multicursor_handle_key    (SuperFilesEditorMulticursor *mc, GdkEventKey *event);
gboolean super_files_editor_multicursor_handle_button (SuperFilesEditorMulticursor *mc, GdkEventButton *event);

#endif /* SUPER_FILES_EDITOR_MULTICURSOR_H */
