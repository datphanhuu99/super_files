/* super-files-editor-pane.c - embedded text editor pane (GtkSourceView) */

#include <config.h>
#include "super-files-editor-pane.h"
#include <gtksourceview/gtksource.h>
#include <glib/gi18n.h>
#include <string.h>

#define BINARY_SNIFF_BYTES 8192

struct _SuperFilesEditorPane {
    GtkBox parent;

    GtkWidget *title_label;
    GtkWidget *source_view;
    GtkSourceBuffer *buffer;
    GtkWidget *info_label;

    GFile *location;
    GCancellable *cancellable;
    gboolean loading;
    gboolean saving;
};

enum { CLOSE_REQUEST, N_SIGNALS };
static guint signals[N_SIGNALS];

G_DEFINE_TYPE (SuperFilesEditorPane, super_files_editor_pane, GTK_TYPE_BOX)

static void
update_title (SuperFilesEditorPane *pane)
{
    g_autofree char *name = NULL;
    g_autofree char *text = NULL;
    g_autofree char *parse_name = NULL;

    if (pane->location == NULL) {
        gtk_label_set_text (GTK_LABEL (pane->title_label), "");
        return;
    }

    name = g_file_get_basename (pane->location);
    text = g_strdup_printf ("%s%s", super_files_editor_pane_get_modified (pane) ? "* " : "", name);
    gtk_label_set_text (GTK_LABEL (pane->title_label), text);
    parse_name = g_file_get_parse_name (pane->location);
    gtk_widget_set_tooltip_text (pane->title_label, parse_name);
}

static void
set_info (SuperFilesEditorPane *pane, const char *message)
{
    gtk_label_set_text (GTK_LABEL (pane->info_label), message != NULL ? message : "");
    gtk_widget_set_visible (pane->info_label, message != NULL);
}

static void
apply_style_scheme (SuperFilesEditorPane *pane)
{
    GtkStyleContext *context = gtk_widget_get_style_context (pane->source_view);
    GdkRGBA fg;
    GtkSourceStyleSchemeManager *manager = gtk_source_style_scheme_manager_get_default ();
    GtkSourceStyleScheme *scheme;
    gboolean dark;

    /* light text on the theme means a dark theme */
    gtk_style_context_get_color (context, GTK_STATE_FLAG_NORMAL, &fg);
    dark = (0.299 * fg.red + 0.587 * fg.green + 0.114 * fg.blue) > 0.5;

    scheme = gtk_source_style_scheme_manager_get_scheme (manager, dark ? "oblivion" : "classic");
    if (scheme != NULL) {
        gtk_source_buffer_set_style_scheme (pane->buffer, scheme);
    }
}

static void
style_updated_cb (GtkWidget *widget, gpointer user_data)
{
    apply_style_scheme (SUPER_FILES_EDITOR_PANE (user_data));
}

static void
modified_changed_cb (GtkTextBuffer *buffer, gpointer user_data)
{
    update_title (SUPER_FILES_EDITOR_PANE (user_data));
}

static void
clear_document (SuperFilesEditorPane *pane)
{
    if (pane->cancellable != NULL) {
        g_cancellable_cancel (pane->cancellable);
        g_clear_object (&pane->cancellable);
    }
    g_clear_object (&pane->location);
    pane->loading = FALSE;
    pane->saving = FALSE;
}

/* ---- loading ---- */

static gboolean
looks_binary (const char *data, gsize length)
{
    gsize n = MIN (length, BINARY_SNIFF_BYTES);

    if (memchr (data, '\0', n) != NULL) {
        return TRUE;
    }
    /* whole-file validity: a truncated multibyte char at the end is tolerated */
    if (!g_utf8_validate (data, length, NULL)) {
        const char *end;
        g_utf8_validate (data, length, &end);
        return (gsize) (data + length - end) > 4;
    }
    return FALSE;
}

static void
load_contents_cb (GObject *source, GAsyncResult *res, gpointer user_data)
{
    SuperFilesEditorPane *pane = user_data;
    g_autoptr(GError) error = NULL;
    g_autofree char *contents = NULL;
    gsize length = 0;
    GtkSourceLanguageManager *lm;
    GtkSourceLanguage *lang;
    g_autofree char *name = NULL;
    g_autoptr(GFile) loaded = NULL;

    g_file_load_contents_finish (G_FILE (source), res, &contents, &length, NULL, &error);
    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_CANCELLED)) {
        return;
    }
    pane->loading = FALSE;

    if (error != NULL) {
        set_info (pane, error->message);
        clear_document (pane);
        update_title (pane);
        return;
    }
    if (looks_binary (contents, length)) {
        set_info (pane, _("This looks like a binary file and cannot be edited."));
        clear_document (pane);
        update_title (pane);
        return;
    }

    gtk_source_buffer_begin_not_undoable_action (pane->buffer);
    gtk_text_buffer_set_text (GTK_TEXT_BUFFER (pane->buffer), contents, (gint) length);
    gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (pane->buffer), FALSE);
    gtk_source_buffer_end_not_undoable_action (pane->buffer);

    name = g_file_get_basename (pane->location);
    lm = gtk_source_language_manager_get_default ();
    lang = gtk_source_language_manager_guess_language (lm, name, NULL);
    gtk_source_buffer_set_language (pane->buffer, lang);

    gtk_widget_set_sensitive (pane->source_view, TRUE);
    set_info (pane, NULL);
    update_title (pane);
    gtk_widget_grab_focus (pane->source_view);
}

static void
query_info_cb (GObject *source, GAsyncResult *res, gpointer user_data)
{
    SuperFilesEditorPane *pane = user_data;
    g_autoptr(GError) error = NULL;
    g_autoptr(GFileInfo) info = g_file_query_info_finish (G_FILE (source), res, &error);

    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_CANCELLED)) {
        return;
    }
    if (error != NULL) {
        pane->loading = FALSE;
        set_info (pane, error->message);
        clear_document (pane);
        update_title (pane);
        return;
    }
    if (g_file_info_get_file_type (info) != G_FILE_TYPE_REGULAR) {
        pane->loading = FALSE;
        set_info (pane, _("Only regular files can be edited."));
        clear_document (pane);
        update_title (pane);
        return;
    }
    if (g_file_info_get_size (info) > SUPER_FILES_EDITOR_MAX_SIZE) {
        pane->loading = FALSE;
        set_info (pane, _("The file is larger than 10 MB and cannot be edited here."));
        clear_document (pane);
        update_title (pane);
        return;
    }
    g_file_load_contents_async (G_FILE (source), pane->cancellable, load_contents_cb, pane);
}

void
super_files_editor_pane_open (SuperFilesEditorPane *pane, GFile *location)
{
    g_return_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane));
    g_return_if_fail (G_IS_FILE (location));

    if (!super_files_editor_pane_confirm_close (pane)) {
        return;
    }
    clear_document (pane);

    gtk_source_buffer_begin_not_undoable_action (pane->buffer);
    gtk_text_buffer_set_text (GTK_TEXT_BUFFER (pane->buffer), "", 0);
    gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (pane->buffer), FALSE);
    gtk_source_buffer_end_not_undoable_action (pane->buffer);
    gtk_widget_set_sensitive (pane->source_view, FALSE);
    set_info (pane, NULL);

    pane->location = g_object_ref (location);
    pane->cancellable = g_cancellable_new ();
    pane->loading = TRUE;
    update_title (pane);

    g_file_query_info_async (location,
                             G_FILE_ATTRIBUTE_STANDARD_TYPE ","
                             G_FILE_ATTRIBUTE_STANDARD_SIZE,
                             G_FILE_QUERY_INFO_NONE, G_PRIORITY_DEFAULT,
                             pane->cancellable, query_info_cb, pane);
}

/* ---- saving ---- */

static char *
get_text (SuperFilesEditorPane *pane, gsize *length)
{
    GtkTextIter start, end;
    char *text;

    gtk_text_buffer_get_bounds (GTK_TEXT_BUFFER (pane->buffer), &start, &end);
    text = gtk_text_buffer_get_text (GTK_TEXT_BUFFER (pane->buffer), &start, &end, TRUE);
    *length = strlen (text);
    return text;
}

static void
save_done_cb (GObject *source, GAsyncResult *res, gpointer user_data)
{
    SuperFilesEditorPane *pane = user_data;
    g_autoptr(GError) error = NULL;

    g_file_replace_contents_finish (G_FILE (source), res, NULL, &error);
    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_CANCELLED)) {
        return;
    }
    pane->saving = FALSE;
    if (error != NULL) {
        set_info (pane, error->message);
        return;
    }
    set_info (pane, NULL);
    gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (pane->buffer), FALSE);
    update_title (pane);
}

void
super_files_editor_pane_save (SuperFilesEditorPane *pane)
{
    g_autofree char *text = NULL;
    gsize length;

    g_return_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane));
    if (pane->location == NULL || pane->loading || pane->saving) {
        return;
    }

    text = get_text (pane, &length);
    pane->saving = TRUE;
    /* g_file_replace_contents_async takes ownership semantics via the copy below */
    g_file_replace_contents_async (pane->location, g_steal_pointer (&text), length,
                                   NULL, FALSE, G_FILE_CREATE_NONE, pane->cancellable,
                                   save_done_cb, pane);
}

static gboolean
save_sync (SuperFilesEditorPane *pane)
{
    g_autofree char *text = NULL;
    g_autoptr(GError) error = NULL;
    gsize length;

    text = get_text (pane, &length);
    if (!g_file_replace_contents (pane->location, text, length, NULL, FALSE,
                                  G_FILE_CREATE_NONE, NULL, NULL, &error)) {
        set_info (pane, error->message);
        return FALSE;
    }
    gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (pane->buffer), FALSE);
    update_title (pane);
    return TRUE;
}

gboolean
super_files_editor_pane_get_modified (SuperFilesEditorPane *pane)
{
    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), FALSE);
    return gtk_text_buffer_get_modified (GTK_TEXT_BUFFER (pane->buffer));
}

GFile *
super_files_editor_pane_get_location (SuperFilesEditorPane *pane)
{
    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), NULL);
    return pane->location;
}

GtkTextBuffer *
super_files_editor_pane_get_buffer (SuperFilesEditorPane *pane)
{
    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), NULL);
    return GTK_TEXT_BUFFER (pane->buffer);
}

gboolean
super_files_editor_pane_confirm_close (SuperFilesEditorPane *pane)
{
    GtkWidget *dialog;
    GtkWindow *parent;
    g_autofree char *name = NULL;
    int response;

    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), TRUE);
    if (!super_files_editor_pane_get_modified (pane) || pane->location == NULL) {
        return TRUE;
    }

    name = g_file_get_basename (pane->location);
    parent = GTK_WINDOW (gtk_widget_get_toplevel (GTK_WIDGET (pane)));
    dialog = gtk_message_dialog_new (gtk_widget_is_toplevel (GTK_WIDGET (parent)) ? parent : NULL,
                                     GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION, GTK_BUTTONS_NONE,
                                     _("Save changes to \"%s\" before closing?"), name);
    gtk_message_dialog_format_secondary_text (GTK_MESSAGE_DIALOG (dialog),
                                              _("Your changes will be lost if you don't save them."));
    gtk_dialog_add_buttons (GTK_DIALOG (dialog),
                            _("Close _without Saving"), GTK_RESPONSE_REJECT,
                            _("_Cancel"), GTK_RESPONSE_CANCEL,
                            _("_Save"), GTK_RESPONSE_ACCEPT, NULL);
    gtk_dialog_set_default_response (GTK_DIALOG (dialog), GTK_RESPONSE_ACCEPT);
    response = gtk_dialog_run (GTK_DIALOG (dialog));
    gtk_widget_destroy (dialog);

    if (response == GTK_RESPONSE_ACCEPT) {
        return save_sync (pane);
    }
    return response == GTK_RESPONSE_REJECT;
}

/* ---- widget ---- */

static gboolean
view_key_press_cb (GtkWidget *widget, GdkEventKey *event, gpointer user_data)
{
    SuperFilesEditorPane *pane = user_data;

    if ((event->state & gtk_accelerator_get_default_mod_mask ()) == GDK_CONTROL_MASK &&
        (event->keyval == GDK_KEY_s || event->keyval == GDK_KEY_S)) {
        super_files_editor_pane_save (pane);
        return TRUE;
    }
    return FALSE;
}

static void
close_clicked_cb (GtkButton *button, gpointer user_data)
{
    g_signal_emit (user_data, signals[CLOSE_REQUEST], 0);
}

static void
super_files_editor_pane_dispose (GObject *object)
{
    SuperFilesEditorPane *pane = SUPER_FILES_EDITOR_PANE (object);

    clear_document (pane);
    g_clear_object (&pane->buffer);
    G_OBJECT_CLASS (super_files_editor_pane_parent_class)->dispose (object);
}

static void
super_files_editor_pane_class_init (SuperFilesEditorPaneClass *klass)
{
    G_OBJECT_CLASS (klass)->dispose = super_files_editor_pane_dispose;

    signals[CLOSE_REQUEST] = g_signal_new ("close-request", G_TYPE_FROM_CLASS (klass),
                                           G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                           G_TYPE_NONE, 0);
}

static void
super_files_editor_pane_init (SuperFilesEditorPane *pane)
{
    GtkWidget *header, *close_button, *scrolled;

    gtk_orientable_set_orientation (GTK_ORIENTABLE (pane), GTK_ORIENTATION_VERTICAL);

    header = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_widget_set_margin_start (header, 6);
    pane->title_label = gtk_label_new ("");
    gtk_label_set_ellipsize (GTK_LABEL (pane->title_label), PANGO_ELLIPSIZE_MIDDLE);
    gtk_widget_set_halign (pane->title_label, GTK_ALIGN_START);
    gtk_box_pack_start (GTK_BOX (header), pane->title_label, TRUE, TRUE, 0);
    close_button = gtk_button_new_from_icon_name ("window-close-symbolic", GTK_ICON_SIZE_MENU);
    gtk_button_set_relief (GTK_BUTTON (close_button), GTK_RELIEF_NONE);
    gtk_widget_set_tooltip_text (close_button, _("Close editor"));
    g_signal_connect (close_button, "clicked", G_CALLBACK (close_clicked_cb), pane);
    gtk_box_pack_end (GTK_BOX (header), close_button, FALSE, FALSE, 0);
    gtk_box_pack_start (GTK_BOX (pane), header, FALSE, FALSE, 0);

    pane->info_label = gtk_label_new ("");
    gtk_label_set_line_wrap (GTK_LABEL (pane->info_label), TRUE);
    gtk_widget_set_margin_start (pane->info_label, 6);
    gtk_widget_set_margin_end (pane->info_label, 6);
    gtk_widget_set_no_show_all (pane->info_label, TRUE);
    gtk_style_context_add_class (gtk_widget_get_style_context (pane->info_label), "error");
    gtk_box_pack_start (GTK_BOX (pane), pane->info_label, FALSE, FALSE, 2);

    pane->buffer = gtk_source_buffer_new (NULL);
    gtk_source_buffer_set_highlight_syntax (pane->buffer, TRUE);
    pane->source_view = gtk_source_view_new_with_buffer (pane->buffer);
    gtk_source_view_set_show_line_numbers (GTK_SOURCE_VIEW (pane->source_view), TRUE);
    gtk_source_view_set_highlight_current_line (GTK_SOURCE_VIEW (pane->source_view), TRUE);
    gtk_source_view_set_auto_indent (GTK_SOURCE_VIEW (pane->source_view), TRUE);
    gtk_source_view_set_tab_width (GTK_SOURCE_VIEW (pane->source_view), 4);
    gtk_text_view_set_monospace (GTK_TEXT_VIEW (pane->source_view), TRUE);
    gtk_widget_set_sensitive (pane->source_view, FALSE);
    g_signal_connect (pane->source_view, "key-press-event", G_CALLBACK (view_key_press_cb), pane);
    g_signal_connect (pane->buffer, "modified-changed", G_CALLBACK (modified_changed_cb), pane);
    g_signal_connect (pane, "style-updated", G_CALLBACK (style_updated_cb), pane);

    scrolled = gtk_scrolled_window_new (NULL, NULL);
    gtk_container_add (GTK_CONTAINER (scrolled), pane->source_view);
    gtk_box_pack_start (GTK_BOX (pane), scrolled, TRUE, TRUE, 0);
    gtk_widget_show_all (GTK_WIDGET (pane));
    gtk_widget_hide (pane->info_label);

    apply_style_scheme (pane);
}

GtkWidget *
super_files_editor_pane_new (void)
{
    return g_object_new (SUPER_FILES_TYPE_EDITOR_PANE, NULL);
}
