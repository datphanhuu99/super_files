/* super-files-editor-pane.c - embedded text editor pane (GtkSourceView) */

#include <config.h>
#include "super-files-editor-pane.h"
#include "super-files-editor-search.h"
#include <gtksourceview/gtksource.h>
#include <glib/gi18n.h>
#include <string.h>

#define BINARY_SNIFF_BYTES 8192

struct _SuperFilesEditorPane {
    GtkBox parent;

    GtkWidget *title_label;
    GtkWidget *source_view;
    GtkWidget *scrolled;
    GtkSourceBuffer *buffer;
    GtkWidget *info_label;
    GtkWidget *search;
    GtkCssProvider *css;

    GFile *location;
    char *etag;
    GCancellable *cancellable;
    gboolean loading;
    gboolean saving;
    gboolean read_only;
    guint change_count;   /* bumped on every buffer change, to spot edits made while saving */

    SuperFilesEditorPromptFunc prompt_func;
    gpointer prompt_data;
};

enum { CLOSE_REQUEST, SAVED, N_SIGNALS };
static guint signals[N_SIGNALS];

G_DEFINE_TYPE (SuperFilesEditorPane, super_files_editor_pane, GTK_TYPE_BOX)

static void start_save (SuperFilesEditorPane *pane, gboolean use_etag);

static void
set_title_text (SuperFilesEditorPane *pane, const char *name, gboolean modified, gboolean read_only)
{
    g_autofree char *text = NULL;

    if (name == NULL) {
        gtk_label_set_text (GTK_LABEL (pane->title_label), "");
        return;
    }
    text = g_strdup_printf ("%s%s%s", modified ? "* " : "", name, read_only ? _(" (read only)") : "");
    gtk_label_set_text (GTK_LABEL (pane->title_label), text);
}

static void
update_title (SuperFilesEditorPane *pane)
{
    g_autofree char *name = NULL;
    g_autofree char *parse_name = NULL;

    if (pane->location == NULL) {
        set_title_text (pane, NULL, FALSE, FALSE);
        return;
    }
    name = g_file_get_basename (pane->location);
    set_title_text (pane, name, super_files_editor_pane_get_modified (pane), pane->read_only);
    parse_name = g_file_get_parse_name (pane->location);
    gtk_widget_set_tooltip_text (pane->title_label, parse_name);
}

static void
set_info (SuperFilesEditorPane *pane, const char *message, gboolean is_error)
{
    GtkStyleContext *ctx = gtk_widget_get_style_context (pane->info_label);

    gtk_label_set_text (GTK_LABEL (pane->info_label), message != NULL ? message : "");
    gtk_widget_set_visible (pane->info_label, message != NULL);
    if (is_error) {
        gtk_style_context_add_class (ctx, "error");
    } else {
        gtk_style_context_remove_class (ctx, "error");
    }
}

static void
apply_style_scheme (SuperFilesEditorPane *pane)
{
    GtkStyleContext *context = gtk_widget_get_style_context (pane->source_view);
    GdkRGBA fg;
    GtkSettings *settings = gtk_settings_get_default ();
    g_autofree char *theme_name = NULL;
    gboolean prefer_dark = FALSE;
    GtkSourceStyleSchemeManager *manager = gtk_source_style_scheme_manager_get_default ();
    GtkSourceStyleScheme *scheme;
    gboolean dark;

    /* light text on the theme means a dark theme */
    gtk_style_context_get_color (context, GTK_STATE_FLAG_NORMAL, &fg);
    dark = (0.299 * fg.red + 0.587 * fg.green + 0.114 * fg.blue) > 0.5;
    g_object_get (settings, "gtk-application-prefer-dark-theme", &prefer_dark,
                  "gtk-theme-name", &theme_name, NULL);
    if (prefer_dark || (theme_name != NULL && strstr (theme_name, "dark") != NULL) ||
        (theme_name != NULL && strstr (theme_name, "Dark") != NULL)) {
        dark = TRUE;
    }

    scheme = gtk_source_style_scheme_manager_get_scheme (manager, dark ? "cobalt" : "classic");
    if (scheme == NULL && dark) {
        scheme = gtk_source_style_scheme_manager_get_scheme (manager, "oblivion");
    }
    if (scheme != NULL && scheme != gtk_source_buffer_get_style_scheme (pane->buffer)) {
        gtk_source_buffer_set_style_scheme (pane->buffer, scheme);
    }
    /* Some GTK themes paint their own text background over the scheme (white
     * box with light text in dark themes): pin background and text colours
     * to the scheme with an application-priority provider. */
    if (scheme != NULL) {
        GtkSourceStyle *text = gtk_source_style_scheme_get_style (scheme, "text");
        g_autofree char *bg = NULL;
        g_autofree char *fgc = NULL;
        g_autofree char *css = NULL;

        if (text != NULL) {
            g_object_get (text, "background", &bg, "foreground", &fgc, NULL);
        }
        if (bg != NULL && fgc != NULL) {
            css = g_strdup_printf (".sf-editor, .sf-editor text { background-color: %s; color: %s; }",
                                   bg, fgc);
            gtk_css_provider_load_from_data (pane->css, css, -1, NULL);
        }
    }
}

static void
style_updated_cb (GtkWidget *widget, gpointer user_data)
{
    apply_style_scheme (SUPER_FILES_EDITOR_PANE (user_data));
}

static void
theme_changed_cb (GObject *settings, GParamSpec *pspec, gpointer user_data)
{
    apply_style_scheme (SUPER_FILES_EDITOR_PANE (user_data));
}

static void
modified_changed_cb (GtkTextBuffer *buffer, gpointer user_data)
{
    update_title (SUPER_FILES_EDITOR_PANE (user_data));
}

static void
buffer_changed_cb (GtkTextBuffer *buffer, gpointer user_data)
{
    SUPER_FILES_EDITOR_PANE (user_data)->change_count++;
}

static void
clear_document (SuperFilesEditorPane *pane)
{
    if (pane->cancellable != NULL) {
        g_cancellable_cancel (pane->cancellable);
        g_clear_object (&pane->cancellable);
    }
    g_clear_object (&pane->location);
    g_clear_pointer (&pane->etag, g_free);
    pane->loading = FALSE;
    pane->saving = FALSE;
    pane->read_only = FALSE;
}

/* Refuse a file: keep its name in the header, hide the edit area. */
static void
reject (SuperFilesEditorPane *pane, const char *message)
{
    g_autofree char *name = pane->location != NULL ? g_file_get_basename (pane->location) : NULL;

    clear_document (pane);
    set_title_text (pane, name, FALSE, FALSE);
    gtk_widget_hide (pane->scrolled);
    gtk_widget_hide (pane->search);
    set_info (pane, message, TRUE);
}

static SuperFilesEditorChoice
run_prompt (SuperFilesEditorPane *pane, SuperFilesEditorPrompt kind)
{
    GtkWidget *dialog;
    GtkWindow *parent;
    g_autofree char *name = NULL;
    int response;

    name = pane->location != NULL ? g_file_get_basename (pane->location) : g_strdup ("");
    if (pane->prompt_func != NULL) {
        return pane->prompt_func (pane, kind, name, pane->prompt_data);
    }

    parent = GTK_WINDOW (gtk_widget_get_toplevel (GTK_WIDGET (pane)));
    if (!gtk_widget_is_toplevel (GTK_WIDGET (parent))) {
        parent = NULL;
    }

    if (kind == SUPER_FILES_EDITOR_PROMPT_DELETED) {
        dialog = gtk_message_dialog_new (parent, GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_NONE,
                                         _("\"%s\" was deleted outside the editor"), name);
        gtk_message_dialog_format_secondary_text (GTK_MESSAGE_DIALOG (dialog),
                                                  _("Create the file again with your text?"));
        gtk_dialog_add_buttons (GTK_DIALOG (dialog),
                                _("_Cancel"), GTK_RESPONSE_CANCEL,
                                _("Create _Again"), GTK_RESPONSE_ACCEPT, NULL);
    } else if (kind == SUPER_FILES_EDITOR_PROMPT_CONFLICT) {
        dialog = gtk_message_dialog_new (parent, GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_NONE,
                                         _("\"%s\" was changed or deleted outside the editor"), name);
        gtk_message_dialog_format_secondary_text (GTK_MESSAGE_DIALOG (dialog),
                                                  _("Overwrite it with your version, or reload the file from disk and lose your changes?"));
        gtk_dialog_add_buttons (GTK_DIALOG (dialog),
                                _("_Reload from Disk"), GTK_RESPONSE_REJECT,
                                _("_Cancel"), GTK_RESPONSE_CANCEL,
                                _("_Overwrite"), GTK_RESPONSE_ACCEPT, NULL);
    } else {
        dialog = gtk_message_dialog_new (parent, GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION, GTK_BUTTONS_NONE,
                                         kind == SUPER_FILES_EDITOR_PROMPT_OPEN_OTHER ?
                                         _("Save changes to \"%s\" before opening another file?") :
                                         _("Save changes to \"%s\" before closing?"), name);
        gtk_message_dialog_format_secondary_text (GTK_MESSAGE_DIALOG (dialog),
                                                  _("Your changes will be lost if you don't save them."));
        gtk_dialog_add_buttons (GTK_DIALOG (dialog),
                                _("Close _without Saving"), GTK_RESPONSE_REJECT,
                                _("_Cancel"), GTK_RESPONSE_CANCEL,
                                _("_Save"), GTK_RESPONSE_ACCEPT, NULL);
    }
    gtk_dialog_set_default_response (GTK_DIALOG (dialog), GTK_RESPONSE_CANCEL);
    response = gtk_dialog_run (GTK_DIALOG (dialog));
    gtk_widget_destroy (dialog);

    if (response == GTK_RESPONSE_ACCEPT) {
        return SUPER_FILES_EDITOR_CHOICE_SAVE;
    }
    if (response == GTK_RESPONSE_REJECT) {
        return SUPER_FILES_EDITOR_CHOICE_DISCARD;
    }
    return SUPER_FILES_EDITOR_CHOICE_CANCEL;
}

void
super_files_editor_pane_set_prompt_func (SuperFilesEditorPane *pane,
                                         SuperFilesEditorPromptFunc func,
                                         gpointer user_data)
{
    pane->prompt_func = func;
    pane->prompt_data = user_data;
}

/* ---- loading ---- */

typedef enum { TEXT_OK, TEXT_BINARY, TEXT_NOT_UTF8 } TextKind;

static TextKind
classify_text (const char *data, gsize length)
{
    gsize n = MIN (length, BINARY_SNIFF_BYTES);
    const char *end;

    if (memchr (data, '\0', n) != NULL) {
        return TEXT_BINARY;
    }
    if (!g_utf8_validate (data, length, &end)) {
        /* a truncated multibyte char at the very end is tolerated */
        if ((gsize) (data + length - end) > 4) {
            return TEXT_NOT_UTF8;
        }
    }
    return TEXT_OK;
}

static void
load_contents_cb (GObject *source, GAsyncResult *res, gpointer user_data)
{
    SuperFilesEditorPane *pane = user_data;
    g_autoptr(GError) error = NULL;
    g_autofree char *contents = NULL;
    g_autofree char *etag = NULL;
    gsize length = 0;
    GtkSourceLanguageManager *lm;
    GtkSourceLanguage *lang;
    g_autofree char *name = NULL;
    TextKind kind;

    g_file_load_contents_finish (G_FILE (source), res, &contents, &length, &etag, &error);
    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_CANCELLED)) {
        return;
    }
    /* a stale answer for a file we are no longer showing */
    if (pane->location != G_FILE (source) || !pane->loading) {
        return;
    }
    pane->loading = FALSE;

    if (error != NULL) {
        reject (pane, error->message);
        return;
    }
    kind = classify_text (contents, length);
    if (kind == TEXT_BINARY) {
        reject (pane, _("This looks like a binary file and cannot be edited."));
        return;
    }
    if (kind == TEXT_NOT_UTF8) {
        reject (pane, _("This file is not UTF-8 text (for example Latin-1) and cannot be edited here."));
        return;
    }

    gtk_source_buffer_begin_not_undoable_action (pane->buffer);
    gtk_text_buffer_set_text (GTK_TEXT_BUFFER (pane->buffer), contents, (gint) length);
    gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (pane->buffer), FALSE);
    gtk_source_buffer_end_not_undoable_action (pane->buffer);

    g_free (pane->etag);
    pane->etag = g_steal_pointer (&etag);

    name = g_file_get_basename (pane->location);
    lm = gtk_source_language_manager_get_default ();
    lang = gtk_source_language_manager_guess_language (lm, name, NULL);
    gtk_source_buffer_set_language (pane->buffer, lang);

    gtk_text_view_set_editable (GTK_TEXT_VIEW (pane->source_view), !pane->read_only);
    super_files_editor_search_set_read_only (SUPER_FILES_EDITOR_SEARCH (pane->search), pane->read_only);
    gtk_widget_set_sensitive (pane->source_view, TRUE);
    gtk_widget_show (pane->scrolled);
    set_info (pane, pane->read_only ? _("This file is read only.") : NULL, FALSE);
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
    if (pane->location != G_FILE (source) || !pane->loading) {
        return;
    }
    if (error != NULL) {
        pane->loading = FALSE;
        reject (pane, error->message);
        return;
    }
    if (g_file_info_get_file_type (info) != G_FILE_TYPE_REGULAR) {
        pane->loading = FALSE;
        reject (pane, _("Only regular files can be edited."));
        return;
    }
    if (g_file_info_get_size (info) > SUPER_FILES_EDITOR_MAX_SIZE) {
        pane->loading = FALSE;
        reject (pane, _("The file is larger than 10 MB and cannot be edited here."));
        return;
    }
    pane->read_only = g_file_info_has_attribute (info, G_FILE_ATTRIBUTE_ACCESS_CAN_WRITE) &&
                      !g_file_info_get_attribute_boolean (info, G_FILE_ATTRIBUTE_ACCESS_CAN_WRITE);
    g_file_load_contents_async (G_FILE (source), pane->cancellable, load_contents_cb, pane);
}

static void
begin_load (SuperFilesEditorPane *pane, GFile *location)
{
    clear_document (pane);

    gtk_source_buffer_begin_not_undoable_action (pane->buffer);
    gtk_text_buffer_set_text (GTK_TEXT_BUFFER (pane->buffer), "", 0);
    gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (pane->buffer), FALSE);
    gtk_source_buffer_end_not_undoable_action (pane->buffer);
    gtk_widget_set_sensitive (pane->source_view, FALSE);
    gtk_widget_show (pane->scrolled);
    set_info (pane, NULL, FALSE);

    pane->location = g_object_ref (location);
    pane->cancellable = g_cancellable_new ();
    pane->loading = TRUE;
    update_title (pane);

    g_file_query_info_async (pane->location,
                             G_FILE_ATTRIBUTE_STANDARD_TYPE ","
                             G_FILE_ATTRIBUTE_STANDARD_SIZE ","
                             G_FILE_ATTRIBUTE_ACCESS_CAN_WRITE,
                             G_FILE_QUERY_INFO_NONE, G_PRIORITY_DEFAULT,
                             pane->cancellable, query_info_cb, pane);
}

void
super_files_editor_pane_open (SuperFilesEditorPane *pane, GFile *location)
{
    g_autoptr(GFile) target = NULL;

    g_return_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane));
    g_return_if_fail (G_IS_FILE (location));

    target = g_object_ref (location);
    if (!super_files_editor_pane_confirm_close (pane, TRUE)) {
        return;
    }
    begin_load (pane, target);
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

static char *
save_error_message (SuperFilesEditorPane *pane, GError *error)
{
    g_autofree char *name = g_file_get_basename (pane->location);

    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_PERMISSION_DENIED)) {
        return g_strdup_printf (_("Cannot save \"%s\": you do not have permission to write it."), name);
    }
    return g_strdup_printf (_("Cannot save \"%s\": %s"), name, error->message);
}

static gboolean
is_conflict (GError *error)
{
    return g_error_matches (error, G_IO_ERROR, G_IO_ERROR_WRONG_ETAG) ||
           g_error_matches (error, G_IO_ERROR, G_IO_ERROR_NOT_FOUND);
}

static void
mark_saved (SuperFilesEditorPane *pane, const char *new_etag, guint snapshot)
{
    g_free (pane->etag);
    pane->etag = g_strdup (new_etag);
    set_info (pane, NULL, FALSE);
    /* text typed while the write was in flight is not on disk yet */
    if (snapshot == pane->change_count) {
        gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (pane->buffer), FALSE);
    }
    update_title (pane);
    g_signal_emit (pane, signals[SAVED], 0);
}

static void
reload_from_disk (SuperFilesEditorPane *pane)
{
    g_autoptr(GFile) location = g_object_ref (pane->location);

    begin_load (pane, location);
}

typedef struct {
    SuperFilesEditorPane *pane;
    GFile *location;
    char *text;
    guint snapshot;
} SaveData;

static void
save_data_free (SaveData *data)
{
    g_object_unref (data->location);
    g_free (data->text);
    g_free (data);
}

static void
save_done_cb (GObject *source, GAsyncResult *res, gpointer user_data)
{
    SaveData *data = user_data;
    SuperFilesEditorPane *pane = data->pane;
    g_autoptr(GError) error = NULL;
    g_autofree char *new_etag = NULL;

    g_file_replace_contents_finish (G_FILE (source), res, &new_etag, &error);
    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_CANCELLED) || pane->location != data->location) {
        save_data_free (data);
        return;
    }
    pane->saving = FALSE;
    if (error == NULL) {
        mark_saved (pane, new_etag, data->snapshot);
    } else if (is_conflict (error)) {
        SuperFilesEditorChoice choice = run_prompt (pane, SUPER_FILES_EDITOR_PROMPT_CONFLICT);

        if (choice == SUPER_FILES_EDITOR_CHOICE_SAVE) {
            start_save (pane, FALSE);
        } else if (choice == SUPER_FILES_EDITOR_CHOICE_DISCARD) {
            reload_from_disk (pane);
        }
    } else {
        g_autofree char *msg = save_error_message (pane, error);
        set_info (pane, msg, TRUE);
    }
    save_data_free (data);
}

static void
start_save (SuperFilesEditorPane *pane, gboolean use_etag)
{
    SaveData *data;
    gsize length;

    if (pane->location == NULL || pane->loading || pane->saving || pane->read_only) {
        return;
    }
    if (use_etag && pane->etag != NULL && !g_file_query_exists (pane->location, NULL)) {
        if (run_prompt (pane, SUPER_FILES_EDITOR_PROMPT_DELETED) != SUPER_FILES_EDITOR_CHOICE_SAVE) {
            return;
        }
        use_etag = FALSE;
    }
    data = g_new0 (SaveData, 1);
    data->pane = pane;
    data->location = g_object_ref (pane->location);
    data->text = get_text (pane, &length);
    data->snapshot = pane->change_count;
    pane->saving = TRUE;
    /* GIO copies the buffer, we keep ownership of data->text */
    g_file_replace_contents_async (data->location, data->text, length,
                                   use_etag ? pane->etag : NULL, FALSE, G_FILE_CREATE_NONE,
                                   pane->cancellable, save_done_cb, data);
}

void
super_files_editor_pane_save (SuperFilesEditorPane *pane)
{
    g_return_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane));
    start_save (pane, TRUE);
}

static gboolean
save_sync (SuperFilesEditorPane *pane)
{
    g_autofree char *text = NULL;
    g_autofree char *new_etag = NULL;
    g_autoptr(GError) error = NULL;
    gsize length;
    guint snapshot = pane->change_count;
    gboolean use_etag = TRUE;

    text = get_text (pane, &length);
    if (pane->etag != NULL && !g_file_query_exists (pane->location, NULL)) {
        if (run_prompt (pane, SUPER_FILES_EDITOR_PROMPT_DELETED) != SUPER_FILES_EDITOR_CHOICE_SAVE) {
            return FALSE;
        }
        use_etag = FALSE;
    }
    for (;;) {
        g_clear_error (&error);
        if (g_file_replace_contents (pane->location, text, length, use_etag ? pane->etag : NULL, FALSE,
                                     G_FILE_CREATE_NONE, &new_etag, NULL, &error)) {
            mark_saved (pane, new_etag, snapshot);
            return TRUE;
        }
        if (use_etag && is_conflict (error)) {
            SuperFilesEditorChoice choice = run_prompt (pane, SUPER_FILES_EDITOR_PROMPT_CONFLICT);

            if (choice == SUPER_FILES_EDITOR_CHOICE_SAVE) {
                use_etag = FALSE;
                continue;
            }
            if (choice == SUPER_FILES_EDITOR_CHOICE_DISCARD) {
                return TRUE;   /* caller is closing and drops our version anyway */
            }
            return FALSE;
        }
        break;
    }
    {
        g_autofree char *msg = save_error_message (pane, error);
        set_info (pane, msg, TRUE);
    }
    return FALSE;
}

gboolean
super_files_editor_pane_get_modified (SuperFilesEditorPane *pane)
{
    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), FALSE);
    return gtk_text_buffer_get_modified (GTK_TEXT_BUFFER (pane->buffer));
}

void
super_files_editor_pane_focus_editor (SuperFilesEditorPane *pane)
{
    gtk_widget_grab_focus (pane->source_view);
}

GtkWidget *
super_files_editor_pane_get_search (SuperFilesEditorPane *pane)
{
    return pane->search;
}

gboolean
super_files_editor_pane_is_busy (SuperFilesEditorPane *pane)
{
    return pane->loading || pane->saving;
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
super_files_editor_pane_confirm_close (SuperFilesEditorPane *pane, gboolean opening_other)
{
    SuperFilesEditorChoice choice;

    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), TRUE);
    if (!super_files_editor_pane_get_modified (pane) || pane->location == NULL) {
        return TRUE;
    }
    choice = run_prompt (pane, opening_other ? SUPER_FILES_EDITOR_PROMPT_OPEN_OTHER
                                             : SUPER_FILES_EDITOR_PROMPT_CLOSE);
    if (choice == SUPER_FILES_EDITOR_CHOICE_SAVE) {
        return save_sync (pane);
    }
    return choice == SUPER_FILES_EDITOR_CHOICE_DISCARD;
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
    if (event->keyval == GDK_KEY_Escape && gtk_widget_get_visible (pane->search) &&
        (event->state & gtk_accelerator_get_default_mod_mask ()) == 0) {
        super_files_editor_search_close (SUPER_FILES_EDITOR_SEARCH (pane->search));
        return TRUE;
    }
    if (pane->location != NULL && !pane->loading) {
        SuperFilesEditorSearch *search = SUPER_FILES_EDITOR_SEARCH (pane->search);
        gboolean shift = (event->state & gtk_accelerator_get_default_mod_mask ()) == GDK_SHIFT_MASK;

        if ((event->state & gtk_accelerator_get_default_mod_mask ()) == GDK_CONTROL_MASK) {
            if (event->keyval == GDK_KEY_f || event->keyval == GDK_KEY_F) {
                super_files_editor_search_show (search, FALSE);
                return TRUE;
            }
            if (event->keyval == GDK_KEY_h || event->keyval == GDK_KEY_H) {
                super_files_editor_search_show (search, TRUE);
                return TRUE;
            }
        }
        if (event->keyval == GDK_KEY_F3 && ((event->state & gtk_accelerator_get_default_mod_mask ()) == 0 || shift)) {
            if (!gtk_widget_get_visible (pane->search)) {
                super_files_editor_search_show (search, FALSE);
            } else if (shift) {
                super_files_editor_search_previous (search);
            } else {
                super_files_editor_search_next (search);
            }
            return TRUE;
        }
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
    g_clear_object (&pane->css);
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
    signals[SAVED] = g_signal_new ("saved", G_TYPE_FROM_CLASS (klass),
                                   G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                   G_TYPE_NONE, 0);
}

static void
super_files_editor_pane_init (SuperFilesEditorPane *pane)
{
    GtkWidget *header, *close_button;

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
    pane->css = gtk_css_provider_new ();
    gtk_style_context_add_class (gtk_widget_get_style_context (pane->source_view), "sf-editor");
    gtk_style_context_add_provider (gtk_widget_get_style_context (pane->source_view),
                                    GTK_STYLE_PROVIDER (pane->css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION + 1);
    g_signal_connect (pane->source_view, "key-press-event", G_CALLBACK (view_key_press_cb), pane);
    g_signal_connect (pane->buffer, "modified-changed", G_CALLBACK (modified_changed_cb), pane);
    g_signal_connect (pane->buffer, "changed", G_CALLBACK (buffer_changed_cb), pane);
    g_signal_connect (pane, "style-updated", G_CALLBACK (style_updated_cb), pane);
    g_signal_connect (pane, "map", G_CALLBACK (style_updated_cb), pane);
    g_signal_connect_object (gtk_settings_get_default (), "notify::gtk-theme-name",
                             G_CALLBACK (theme_changed_cb), pane, 0);

    pane->search = super_files_editor_search_new ();
    super_files_editor_search_set_view (SUPER_FILES_EDITOR_SEARCH (pane->search), GTK_SOURCE_VIEW (pane->source_view));
    gtk_box_pack_start (GTK_BOX (pane), pane->search, FALSE, FALSE, 2);
    /* Ctrl+S / Ctrl+F / F3 also work while the focus is on the bar's widgets */
    g_signal_connect_after (pane->search, "key-press-event", G_CALLBACK (view_key_press_cb), pane);

    pane->scrolled = gtk_scrolled_window_new (NULL, NULL);
    gtk_container_add (GTK_CONTAINER (pane->scrolled), pane->source_view);
    gtk_box_pack_start (GTK_BOX (pane), pane->scrolled, TRUE, TRUE, 0);

    /* Show the children but not the pane itself: the window shows it on F4. */
    gtk_widget_show_all (header);
    gtk_widget_show_all (pane->scrolled);
    /* the search bar stays hidden until Ctrl+F / Ctrl+H */

    apply_style_scheme (pane);
}

GtkWidget *
super_files_editor_pane_new (void)
{
    return g_object_new (SUPER_FILES_TYPE_EDITOR_PANE, NULL);
}
