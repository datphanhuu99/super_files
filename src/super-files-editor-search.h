/* super-files-editor-search.h - find / replace bar for the embedded editor
 *
 * One search context per GtkSourceBuffer (kept on the buffer), so a future tab
 * bar only has to call set_view when the tab changes; the options (case,
 * regex, whole word) are shared through one GtkSourceSearchSettings.
 */

#ifndef SUPER_FILES_EDITOR_SEARCH_H
#define SUPER_FILES_EDITOR_SEARCH_H

#include <gtk/gtk.h>
#include <gtksourceview/gtksource.h>

#define SUPER_FILES_TYPE_EDITOR_SEARCH (super_files_editor_search_get_type())

G_DECLARE_FINAL_TYPE (SuperFilesEditorSearch, super_files_editor_search, SUPER_FILES, EDITOR_SEARCH, GtkBox)

GtkWidget *super_files_editor_search_new          (void);

/* The view whose buffer is searched; creates (or reuses) that buffer's context */
void       super_files_editor_search_set_view     (SuperFilesEditorSearch *search,
                                                   GtkSourceView          *view);
/* Show the bar. Takes the selected text as the pattern when it is a single line. */
void       super_files_editor_search_show         (SuperFilesEditorSearch *search,
                                                   gboolean                with_replace);
/* Hide the bar and give focus back to the view */
void       super_files_editor_search_close        (SuperFilesEditorSearch *search);
void       super_files_editor_search_next         (SuperFilesEditorSearch *search);
void       super_files_editor_search_previous     (SuperFilesEditorSearch *search);
/* Read-only documents: no replace */
void       super_files_editor_search_set_read_only (SuperFilesEditorSearch *search,
                                                    gboolean                read_only);
GtkSourceSearchSettings *super_files_editor_search_get_settings (SuperFilesEditorSearch *search);
GtkSourceSearchContext  *super_files_editor_search_get_context  (SuperFilesEditorSearch *search);
void       super_files_editor_search_replace_one  (SuperFilesEditorSearch *search);
void       super_files_editor_search_replace_all  (SuperFilesEditorSearch *search);
/* Test helpers */
void       super_files_editor_search_set_text     (SuperFilesEditorSearch *search, const char *text);
void       super_files_editor_search_set_replacement (SuperFilesEditorSearch *search, const char *text);
const char *super_files_editor_search_get_status  (SuperFilesEditorSearch *search);

#endif /* SUPER_FILES_EDITOR_SEARCH_H */
