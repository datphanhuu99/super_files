/* super-files-editor-pane.c - embedded multi-tab text editor pane (GtkSourceView)
 *
 * One Doc per tab: its own buffer, view, location, etag, change counter and
 * search context (the search options are shared through the search bar).
 */

#include <config.h>
#include "super-files-editor-pane.h"
#include "super-files-editor-search.h"
#include "super-files-editor-multicursor.h"
#include <gtksourceview/gtksource.h>
#include <glib/gi18n.h>
#include <string.h>

#define BINARY_SNIFF_BYTES 8192

typedef struct _Doc Doc;

struct _SuperFilesEditorPane {
    GtkBox parent;

    GtkWidget *notebook;
    GtkWidget *search;
    GtkCssProvider *css;
    GtkCssProvider *tab_css;
    GList *docs;             /* Doc*, in tab order of creation (not of display) */
    gboolean minimap;

    SuperFilesEditorPromptFunc prompt_func;
    gpointer prompt_data;
};

struct _Doc {
    int refs;
    gboolean closed;
    SuperFilesEditorPane *pane;

    GtkWidget *page;         /* notebook page: info label + scrolled view */
    GtkWidget *source_view;
    GtkWidget *scrolled;
    GtkWidget *map;          /* GtkSourceMap */
    SuperFilesEditorMulticursor *mc;
    GtkWidget *info_label;
    GtkWidget *tab_label;    /* text of the tab */
    GtkWidget *tab_box;
    GtkSourceBuffer *buffer;

    GFile *location;
    char *name;              /* kept after a refusal, when location is cleared */
    char *etag;
    GCancellable *cancellable;
    gboolean loading;
    gboolean saving;
    gboolean read_only;
    guint change_count;      /* bumped on every buffer change, to spot edits made while saving */
};

enum { CLOSE_REQUEST, SAVED, MESSAGE, MINIMAP_CHANGED, N_SIGNALS };
static guint signals[N_SIGNALS];

G_DEFINE_TYPE (SuperFilesEditorPane, super_files_editor_pane, GTK_TYPE_BOX)

static void start_save (Doc *doc, gboolean use_etag);
static void begin_load (Doc *doc, GFile *location);
static void remove_doc (SuperFilesEditorPane *pane, Doc *doc);
static void update_tab_labels (SuperFilesEditorPane *pane);

/* ---- Doc helpers ---- */

static Doc *doc_ref (Doc *doc) { doc->refs++; return doc; }

static void
doc_unref (Doc *doc)
{
    if (--doc->refs > 0) {
        return;
    }
    g_clear_object (&doc->location);
    g_clear_object (&doc->cancellable);
    g_free (doc->etag);
    g_free (doc->name);
    g_free (doc);
}

static Doc *
current_doc (SuperFilesEditorPane *pane)
{
    int n = gtk_notebook_get_current_page (GTK_NOTEBOOK (pane->notebook));
    GtkWidget *page = n >= 0 ? gtk_notebook_get_nth_page (GTK_NOTEBOOK (pane->notebook), n) : NULL;

    return page != NULL ? g_object_get_data (G_OBJECT (page), "sf-doc") : NULL;
}

static Doc *
nth_doc (SuperFilesEditorPane *pane, int n)
{
    GtkWidget *page = gtk_notebook_get_nth_page (GTK_NOTEBOOK (pane->notebook), n);

    return page != NULL ? g_object_get_data (G_OBJECT (page), "sf-doc") : NULL;
}

static gboolean
doc_modified (Doc *doc)
{
    return gtk_text_buffer_get_modified (GTK_TEXT_BUFFER (doc->buffer));
}

static char *
doc_basename (Doc *doc)
{
    if (doc->location != NULL) {
        return g_file_get_basename (doc->location);
    }
    return g_strdup (doc->name != NULL ? doc->name : "");
}

static void
set_info (Doc *doc, const char *message, gboolean is_error)
{
    GtkStyleContext *ctx = gtk_widget_get_style_context (doc->info_label);

    gtk_label_set_text (GTK_LABEL (doc->info_label), message != NULL ? message : "");
    gtk_widget_set_visible (doc->info_label, message != NULL);
    if (is_error) {
        gtk_style_context_add_class (ctx, "error");
    } else {
        gtk_style_context_remove_class (ctx, "error");
    }
}

/* Name of a document: the file name, plus its parent folder when another open tab has the same name */
static char *
doc_unique_name (Doc *doc)
{
    g_autofree char *name = doc_basename (doc);
    SuperFilesEditorPane *pane = doc->pane;

    for (GList *m = pane->docs; m != NULL; m = m->next) {
        Doc *other = m->data;
        g_autofree char *oname = NULL;

        if (other == doc) {
            continue;
        }
        oname = doc_basename (other);
        if (g_strcmp0 (name, oname) == 0 && doc->location != NULL) {
            g_autoptr(GFile) parent = g_file_get_parent (doc->location);
            g_autofree char *pname = parent != NULL ? g_file_get_basename (parent) : NULL;

            return g_strdup_printf ("%s (%s)", name, pname != NULL ? pname : "/");
        }
    }
    return g_steal_pointer (&name);
}

/* Tab text: "* name"; the same text (without the star) is used in the tab list and in the questions */
static void
update_tab_labels (SuperFilesEditorPane *pane)
{
    for (GList *l = pane->docs; l != NULL; l = l->next) {
        Doc *doc = l->data;
        g_autofree char *name = doc_unique_name (doc);
        g_autofree char *text = g_strdup_printf ("%s%s%s", doc_modified (doc) ? "* " : "", name,
                                                doc->read_only ? _(" (read only)") : "");

        gtk_label_set_text (GTK_LABEL (doc->tab_label), text);
        gtk_notebook_set_menu_label_text (GTK_NOTEBOOK (pane->notebook), doc->page, text);
        if (doc->location != NULL) {
            g_autofree char *parse_name = g_file_get_parse_name (doc->location);

            gtk_widget_set_tooltip_text (doc->tab_box, parse_name);
        }
    }
}

static void
apply_style_scheme (SuperFilesEditorPane *pane)
{
    Doc *first = pane->docs != NULL ? pane->docs->data : NULL;
    GtkStyleContext *context;
    GdkRGBA fg;
    GtkSettings *settings = gtk_settings_get_default ();
    g_autofree char *theme_name = NULL;
    gboolean prefer_dark = FALSE;
    GtkSourceStyleSchemeManager *manager = gtk_source_style_scheme_manager_get_default ();
    GtkSourceStyleScheme *scheme;
    gboolean dark;

    if (first == NULL) {
        return;
    }
    context = gtk_widget_get_style_context (first->source_view);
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
    if (scheme == NULL) {
        return;
    }
    for (GList *l = pane->docs; l != NULL; l = l->next) {
        Doc *doc = l->data;

        if (scheme != gtk_source_buffer_get_style_scheme (doc->buffer)) {
            gtk_source_buffer_set_style_scheme (doc->buffer, scheme);
        }
    }
    {
        gboolean is_dark = (scheme == gtk_source_style_scheme_manager_get_scheme (manager, "cobalt") ||
                            scheme == gtk_source_style_scheme_manager_get_scheme (manager, "oblivion"));

        /* the selected tab must stand out: bold, and a brighter underline in dark themes */
        gtk_css_provider_load_from_data (pane->tab_css, is_dark
            ? ".sf-tabs tab:checked { box-shadow: inset 0 -3px #78aeed; } .sf-tabs tab:checked label { font-weight: bold; }"
              " textview.scrubber { background-color: rgba(255,255,255,0.22); border: 1px solid rgba(255,255,255,0.55); }"
            : ".sf-tabs tab:checked label { font-weight: bold; }"
              " textview.scrubber { background-color: rgba(0,0,0,0.14); border: 1px solid rgba(0,0,0,0.45); }", -1, NULL);
    }
    /* Some GTK themes paint their own text background over the scheme (white
     * box with light text in dark themes): pin background and text colours
     * to the scheme with an application-priority provider. */
    {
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
    Doc *doc = user_data;

    update_tab_labels (doc->pane);
}

static void
buffer_changed_cb (GtkTextBuffer *buffer, gpointer user_data)
{
    ((Doc *) user_data)->change_count++;
}

static void
doc_cancel (Doc *doc)
{
    if (doc->cancellable != NULL) {
        g_cancellable_cancel (doc->cancellable);
        g_clear_object (&doc->cancellable);
    }
}

static void
clear_document (Doc *doc)
{
    doc_cancel (doc);
    g_clear_object (&doc->location);
    g_clear_pointer (&doc->etag, g_free);
    doc->loading = FALSE;
    doc->saving = FALSE;
    doc->read_only = FALSE;
}

/* Refuse a file: no dead tab, the reason goes to the status bar (signal "message") */
static void
reject (Doc *doc, const char *message)
{
    SuperFilesEditorPane *pane = doc->pane;
    g_autofree char *name = doc_basename (doc);
    g_autofree char *text = g_strdup_printf ("%s: %s", name, message);

    g_signal_emit (pane, signals[MESSAGE], 0, text);
    remove_doc (pane, doc);
    if (pane->docs == NULL) {
        g_signal_emit (pane, signals[CLOSE_REQUEST], 0);
    }
}

static SuperFilesEditorChoice
run_prompt (SuperFilesEditorPane *pane, SuperFilesEditorPrompt kind, const char *name)
{
    GtkWidget *dialog;
    GtkWindow *parent;
    int response;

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
    } else if (kind == SUPER_FILES_EDITOR_PROMPT_CLOSE_ALL) {
        dialog = gtk_message_dialog_new (parent, GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION, GTK_BUTTONS_NONE,
                                         _("Save changes to these files before closing?"));
        gtk_message_dialog_format_secondary_text (GTK_MESSAGE_DIALOG (dialog),
                                                  _("%s\n\nYour changes will be lost if you don't save them."), name);
        gtk_dialog_add_buttons (GTK_DIALOG (dialog),
                                _("Close _without Saving"), GTK_RESPONSE_REJECT,
                                _("_Cancel"), GTK_RESPONSE_CANCEL,
                                _("_Save All"), GTK_RESPONSE_ACCEPT, NULL);
    } else {
        dialog = gtk_message_dialog_new (parent, GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION, GTK_BUTTONS_NONE,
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
    super_files_editor_pane_focus_editor (pane);   /* after Cancel the user keeps typing */

    if (response == GTK_RESPONSE_ACCEPT) {
        return SUPER_FILES_EDITOR_CHOICE_SAVE;
    }
    if (response == GTK_RESPONSE_REJECT) {
        return SUPER_FILES_EDITOR_CHOICE_DISCARD;
    }
    return SUPER_FILES_EDITOR_CHOICE_CANCEL;
}

static SuperFilesEditorChoice
run_doc_prompt (Doc *doc, SuperFilesEditorPrompt kind)
{
    g_autofree char *name = doc_unique_name (doc);

    return run_prompt (doc->pane, kind, name);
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
    Doc *doc = user_data;
    g_autoptr(GError) error = NULL;
    g_autofree char *contents = NULL;
    g_autofree char *etag = NULL;
    gsize length = 0;
    GtkSourceLanguageManager *lm;
    GtkSourceLanguage *lang;
    g_autofree char *name = NULL;
    TextKind kind;

    g_file_load_contents_finish (G_FILE (source), res, &contents, &length, &etag, &error);
    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_CANCELLED) || doc->closed ||
        doc->location != G_FILE (source) || !doc->loading) {
        doc_unref (doc);
        return;
    }
    doc->loading = FALSE;

    if (error != NULL) {
        reject (doc, error->message);
    } else if ((kind = classify_text (contents, length)) == TEXT_BINARY) {
        reject (doc, _("This looks like a binary file and cannot be edited."));
    } else if (kind == TEXT_NOT_UTF8) {
        reject (doc, _("This file is not UTF-8 text (for example Latin-1) and cannot be edited here."));
    } else {
        gtk_source_buffer_begin_not_undoable_action (doc->buffer);
        gtk_text_buffer_set_text (GTK_TEXT_BUFFER (doc->buffer), contents, (gint) length);
        gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (doc->buffer), FALSE);
        gtk_source_buffer_end_not_undoable_action (doc->buffer);

        g_free (doc->etag);
        doc->etag = g_steal_pointer (&etag);

        name = g_file_get_basename (doc->location);
        lm = gtk_source_language_manager_get_default ();
        lang = gtk_source_language_manager_guess_language (lm, name, NULL);
        gtk_source_buffer_set_language (doc->buffer, lang);

        gtk_text_view_set_editable (GTK_TEXT_VIEW (doc->source_view), !doc->read_only);
        gtk_widget_set_sensitive (doc->source_view, TRUE);
        gtk_widget_show (doc->scrolled);
        set_info (doc, doc->read_only ? _("This file is read only.") : NULL, FALSE);
        update_tab_labels (doc->pane);
        if (current_doc (doc->pane) == doc) {
            super_files_editor_search_set_read_only (SUPER_FILES_EDITOR_SEARCH (doc->pane->search), doc->read_only);
            gtk_widget_grab_focus (doc->source_view);
        }
    }
    doc_unref (doc);
}

static void
query_info_cb (GObject *source, GAsyncResult *res, gpointer user_data)
{
    Doc *doc = user_data;
    g_autoptr(GError) error = NULL;
    g_autoptr(GFileInfo) info = g_file_query_info_finish (G_FILE (source), res, &error);

    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_CANCELLED) || doc->closed ||
        doc->location != G_FILE (source) || !doc->loading) {
        doc_unref (doc);
        return;
    }
    if (error != NULL) {
        doc->loading = FALSE;
        reject (doc, error->message);
    } else if (g_file_info_get_file_type (info) != G_FILE_TYPE_REGULAR) {
        doc->loading = FALSE;
        reject (doc, _("Only regular files can be edited."));
    } else if (g_file_info_get_size (info) > SUPER_FILES_EDITOR_MAX_SIZE) {
        doc->loading = FALSE;
        reject (doc, _("The file is larger than 10 MB and cannot be edited here."));
    } else {
        doc->read_only = g_file_info_has_attribute (info, G_FILE_ATTRIBUTE_ACCESS_CAN_WRITE) &&
                         !g_file_info_get_attribute_boolean (info, G_FILE_ATTRIBUTE_ACCESS_CAN_WRITE);
        g_file_load_contents_async (G_FILE (source), doc->cancellable, load_contents_cb, doc_ref (doc));
    }
    doc_unref (doc);
}

static void
begin_load (Doc *doc, GFile *location)
{
    g_autoptr(GFile) loc = g_object_ref (location);

    clear_document (doc);
    if (doc->mc != NULL) {
        super_files_editor_multicursor_clear (doc->mc);
    }

    gtk_source_buffer_begin_not_undoable_action (doc->buffer);
    gtk_text_buffer_set_text (GTK_TEXT_BUFFER (doc->buffer), "", 0);
    gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (doc->buffer), FALSE);
    gtk_source_buffer_end_not_undoable_action (doc->buffer);
    gtk_widget_set_sensitive (doc->source_view, FALSE);
    gtk_widget_show (doc->scrolled);
    set_info (doc, NULL, FALSE);

    doc->location = g_steal_pointer (&loc);
    doc->cancellable = g_cancellable_new ();
    doc->loading = TRUE;
    update_tab_labels (doc->pane);

    g_file_query_info_async (doc->location,
                             G_FILE_ATTRIBUTE_STANDARD_TYPE ","
                             G_FILE_ATTRIBUTE_STANDARD_SIZE ","
                             G_FILE_ATTRIBUTE_ACCESS_CAN_WRITE,
                             G_FILE_QUERY_INFO_NONE, G_PRIORITY_DEFAULT,
                             doc->cancellable, query_info_cb, doc_ref (doc));
}

/* ---- saving ---- */

static char *
get_text (Doc *doc, gsize *length)
{
    GtkTextIter start, end;
    char *text;

    gtk_text_buffer_get_bounds (GTK_TEXT_BUFFER (doc->buffer), &start, &end);
    text = gtk_text_buffer_get_text (GTK_TEXT_BUFFER (doc->buffer), &start, &end, TRUE);
    *length = strlen (text);
    return text;
}

static char *
save_error_message (Doc *doc, GError *error)
{
    g_autofree char *name = doc_basename (doc);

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
mark_saved (Doc *doc, const char *new_etag, guint snapshot)
{
    g_free (doc->etag);
    doc->etag = g_strdup (new_etag);
    set_info (doc, NULL, FALSE);
    /* text typed while the write was in flight is not on disk yet */
    if (snapshot == doc->change_count) {
        gtk_text_buffer_set_modified (GTK_TEXT_BUFFER (doc->buffer), FALSE);
    }
    update_tab_labels (doc->pane);
    g_signal_emit (doc->pane, signals[SAVED], 0);
}

static void
reload_from_disk (Doc *doc)
{
    g_autoptr(GFile) location = g_object_ref (doc->location);

    begin_load (doc, location);
}

typedef struct {
    Doc *doc;
    GFile *location;
    char *text;
    guint snapshot;
} SaveData;

static void
save_data_free (SaveData *data)
{
    g_object_unref (data->location);
    g_free (data->text);
    doc_unref (data->doc);
    g_free (data);
}

static void
save_done_cb (GObject *source, GAsyncResult *res, gpointer user_data)
{
    SaveData *data = user_data;
    Doc *doc = data->doc;
    g_autoptr(GError) error = NULL;
    g_autofree char *new_etag = NULL;

    g_file_replace_contents_finish (G_FILE (source), res, &new_etag, &error);
    if (g_error_matches (error, G_IO_ERROR, G_IO_ERROR_CANCELLED) || doc->closed ||
        doc->location != data->location) {
        save_data_free (data);
        return;
    }
    doc->saving = FALSE;
    if (error == NULL) {
        mark_saved (doc, new_etag, data->snapshot);
    } else if (is_conflict (error)) {
        SuperFilesEditorChoice choice = run_doc_prompt (doc, SUPER_FILES_EDITOR_PROMPT_CONFLICT);

        if (choice == SUPER_FILES_EDITOR_CHOICE_SAVE) {
            start_save (doc, FALSE);
        } else if (choice == SUPER_FILES_EDITOR_CHOICE_DISCARD) {
            reload_from_disk (doc);
        }
    } else {
        g_autofree char *msg = save_error_message (doc, error);
        set_info (doc, msg, TRUE);
    }
    save_data_free (data);
}

static void
start_save (Doc *doc, gboolean use_etag)
{
    SaveData *data;
    gsize length;

    if (doc->location == NULL || doc->loading || doc->saving || doc->read_only) {
        return;
    }
    if (use_etag && doc->etag != NULL && !g_file_query_exists (doc->location, NULL)) {
        if (run_doc_prompt (doc, SUPER_FILES_EDITOR_PROMPT_DELETED) != SUPER_FILES_EDITOR_CHOICE_SAVE) {
            return;
        }
        use_etag = FALSE;
    }
    data = g_new0 (SaveData, 1);
    data->doc = doc_ref (doc);
    data->location = g_object_ref (doc->location);
    data->text = get_text (doc, &length);
    data->snapshot = doc->change_count;
    doc->saving = TRUE;
    /* GIO copies the buffer, we keep ownership of data->text */
    g_file_replace_contents_async (data->location, data->text, length,
                                   use_etag ? doc->etag : NULL, FALSE, G_FILE_CREATE_NONE,
                                   doc->cancellable, save_done_cb, data);
}

static gboolean
save_sync (Doc *doc)
{
    g_autofree char *text = NULL;
    g_autofree char *new_etag = NULL;
    g_autoptr(GError) error = NULL;
    gsize length;
    guint snapshot = doc->change_count;
    gboolean use_etag = TRUE;

    if (doc->location == NULL || doc->read_only) {
        return FALSE;
    }
    text = get_text (doc, &length);
    if (doc->etag != NULL && !g_file_query_exists (doc->location, NULL)) {
        if (run_doc_prompt (doc, SUPER_FILES_EDITOR_PROMPT_DELETED) != SUPER_FILES_EDITOR_CHOICE_SAVE) {
            return FALSE;
        }
        use_etag = FALSE;
    }
    for (;;) {
        g_clear_error (&error);
        if (g_file_replace_contents (doc->location, text, length, use_etag ? doc->etag : NULL, FALSE,
                                     G_FILE_CREATE_NONE, &new_etag, NULL, &error)) {
            mark_saved (doc, new_etag, snapshot);
            return TRUE;
        }
        if (use_etag && is_conflict (error)) {
            SuperFilesEditorChoice choice = run_doc_prompt (doc, SUPER_FILES_EDITOR_PROMPT_CONFLICT);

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
        g_autofree char *msg = save_error_message (doc, error);
        set_info (doc, msg, TRUE);
    }
    return FALSE;
}

/* ---- tabs ---- */

/* Ask about one document. TRUE when it may be closed. */
static gboolean
confirm_doc (Doc *doc)
{
    SuperFilesEditorChoice choice;

    if (!doc_modified (doc) || doc->location == NULL) {
        return TRUE;
    }
    choice = run_doc_prompt (doc, SUPER_FILES_EDITOR_PROMPT_CLOSE);
    if (choice == SUPER_FILES_EDITOR_CHOICE_SAVE) {
        return save_sync (doc);
    }
    return choice == SUPER_FILES_EDITOR_CHOICE_DISCARD;
}

static void
close_doc_tab (SuperFilesEditorPane *pane, Doc *doc)
{
    remove_doc (pane, doc);
    if (pane->docs == NULL) {
        g_signal_emit (pane, signals[CLOSE_REQUEST], 0);   /* last tab: the window hides the pane */
    }
}

gboolean
super_files_editor_pane_close_tab (SuperFilesEditorPane *pane, int n)
{
    Doc *doc = nth_doc (pane, n);

    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), FALSE);
    if (doc == NULL || !confirm_doc (doc)) {
        return FALSE;
    }
    close_doc_tab (pane, doc);
    return TRUE;
}

static void
tab_close_clicked_cb (GtkButton *button, gpointer user_data)
{
    Doc *doc = user_data;
    int n = gtk_notebook_page_num (GTK_NOTEBOOK (doc->pane->notebook), doc->page);

    super_files_editor_pane_close_tab (doc->pane, n);
}

static gboolean
tab_button_press_cb (GtkWidget *widget, GdkEventButton *event, gpointer user_data)
{
    Doc *doc = user_data;

    if (event->button == 2 && event->type == GDK_BUTTON_PRESS) {   /* middle click closes */
        int n = gtk_notebook_page_num (GTK_NOTEBOOK (doc->pane->notebook), doc->page);

        super_files_editor_pane_close_tab (doc->pane, n);
        return TRUE;
    }
    return FALSE;
}

static gboolean view_key_press_cb (GtkWidget *widget, GdkEventKey *event, gpointer user_data);

static gboolean
view_button_press_cb (GtkWidget *widget, GdkEventButton *event, gpointer user_data)
{
    Doc *doc = user_data;

    return doc->location != NULL && !doc->loading &&
           super_files_editor_multicursor_handle_button (doc->mc, event);   /* Ctrl+click adds a cursor */
}

static void
view_realize_cb (GtkWidget *widget, gpointer user_data)
{
    apply_style_scheme (SUPER_FILES_EDITOR_PANE (user_data));
}

static Doc *
doc_new (SuperFilesEditorPane *pane)
{
    Doc *doc = g_new0 (Doc, 1);
    GtkWidget *close_button;
    GtkStyleContext *ctx;

    doc->refs = 1;
    doc->pane = pane;

    doc->page = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
    g_object_set_data (G_OBJECT (doc->page), "sf-doc", doc);

    doc->info_label = gtk_label_new ("");
    gtk_label_set_line_wrap (GTK_LABEL (doc->info_label), TRUE);
    gtk_widget_set_margin_start (doc->info_label, 6);
    gtk_widget_set_margin_end (doc->info_label, 6);
    gtk_widget_set_no_show_all (doc->info_label, TRUE);
    gtk_box_pack_start (GTK_BOX (doc->page), doc->info_label, FALSE, FALSE, 2);

    doc->buffer = gtk_source_buffer_new (NULL);
    gtk_source_buffer_set_highlight_syntax (doc->buffer, TRUE);
    doc->source_view = gtk_source_view_new_with_buffer (doc->buffer);
    gtk_source_view_set_show_line_numbers (GTK_SOURCE_VIEW (doc->source_view), TRUE);
    gtk_source_view_set_highlight_current_line (GTK_SOURCE_VIEW (doc->source_view), TRUE);
    gtk_source_view_set_auto_indent (GTK_SOURCE_VIEW (doc->source_view), TRUE);
    gtk_source_view_set_tab_width (GTK_SOURCE_VIEW (doc->source_view), 4);
    gtk_text_view_set_monospace (GTK_TEXT_VIEW (doc->source_view), TRUE);
    gtk_widget_set_sensitive (doc->source_view, FALSE);
    ctx = gtk_widget_get_style_context (doc->source_view);
    gtk_style_context_add_class (ctx, "sf-editor");
    gtk_style_context_add_provider (ctx, GTK_STYLE_PROVIDER (pane->css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION + 1);
    g_signal_connect (doc->source_view, "key-press-event", G_CALLBACK (view_key_press_cb), pane);
    g_signal_connect (doc->source_view, "realize", G_CALLBACK (view_realize_cb), pane);
    g_signal_connect (doc->buffer, "modified-changed", G_CALLBACK (modified_changed_cb), doc);
    g_signal_connect (doc->buffer, "changed", G_CALLBACK (buffer_changed_cb), doc);

    doc->scrolled = gtk_scrolled_window_new (NULL, NULL);
    gtk_container_add (GTK_CONTAINER (doc->scrolled), doc->source_view);
    {
        GtkWidget *body = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);

        gtk_box_pack_start (GTK_BOX (body), doc->scrolled, TRUE, TRUE, 0);
        /* minimap: follows the buffer's style scheme, so it is light/dark with the editor */
        doc->map = gtk_source_map_new ();
        gtk_source_map_set_view (GTK_SOURCE_MAP (doc->map), GTK_SOURCE_VIEW (doc->source_view));
        gtk_widget_set_size_request (doc->map, 80, -1);
        {
            PangoFontDescription *fd = pango_font_description_from_string ("Monospace 2");   /* readable, fills the column */

            g_object_set (doc->map, "font-desc", fd, NULL);
            pango_font_description_free (fd);
        }
        gtk_widget_set_no_show_all (doc->map, TRUE);
        gtk_widget_set_visible (doc->map, pane->minimap);
        gtk_style_context_add_class (gtk_widget_get_style_context (doc->map), "sf-editor");
        gtk_style_context_add_provider (gtk_widget_get_style_context (doc->map), GTK_STYLE_PROVIDER (pane->css),
                                        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION + 1);
        gtk_box_pack_start (GTK_BOX (body), doc->map, FALSE, FALSE, 0);
        gtk_widget_show_all (body);
        gtk_box_pack_start (GTK_BOX (doc->page), body, TRUE, TRUE, 0);
    }
    doc->mc = super_files_editor_multicursor_new (GTK_SOURCE_VIEW (doc->source_view));
    g_signal_connect (doc->source_view, "button-press-event", G_CALLBACK (view_button_press_cb), doc);
    gtk_widget_show (doc->page);

    /* tab label: text + close button, middle click closes */
    doc->tab_box = gtk_event_box_new ();
    {
        GtkWidget *box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 4);

        doc->tab_label = gtk_label_new ("");
        gtk_label_set_ellipsize (GTK_LABEL (doc->tab_label), PANGO_ELLIPSIZE_MIDDLE);
        gtk_label_set_width_chars (GTK_LABEL (doc->tab_label), 6);   /* tabs shrink to this (middle ellipsis), then the strip scrolls */
        gtk_label_set_max_width_chars (GTK_LABEL (doc->tab_label), 20);
        gtk_box_pack_start (GTK_BOX (box), doc->tab_label, TRUE, TRUE, 0);
        close_button = gtk_button_new_from_icon_name ("window-close-symbolic", GTK_ICON_SIZE_MENU);
        gtk_button_set_relief (GTK_BUTTON (close_button), GTK_RELIEF_NONE);
        gtk_widget_set_focus_on_click (close_button, FALSE);
        gtk_widget_set_tooltip_text (close_button, _("Close tab (Ctrl+W)"));
        g_signal_connect (close_button, "clicked", G_CALLBACK (tab_close_clicked_cb), doc);
        gtk_box_pack_start (GTK_BOX (box), close_button, FALSE, FALSE, 0);
        gtk_container_add (GTK_CONTAINER (doc->tab_box), box);
        gtk_widget_show_all (doc->tab_box);
    }
    gtk_widget_add_events (doc->tab_box, GDK_BUTTON_PRESS_MASK);
    g_signal_connect (doc->tab_box, "button-press-event", G_CALLBACK (tab_button_press_cb), doc);
    return doc;
}

static Doc *
find_doc (SuperFilesEditorPane *pane, GFile *location)
{
    for (GList *l = pane->docs; l != NULL; l = l->next) {
        Doc *doc = l->data;

        if (doc->location != NULL && g_file_equal (doc->location, location)) {
            return doc;
        }
    }
    return NULL;
}

static void
remove_doc (SuperFilesEditorPane *pane, Doc *doc)
{
    int n = gtk_notebook_page_num (GTK_NOTEBOOK (pane->notebook), doc->page);

    doc->closed = TRUE;
    doc_cancel (doc);
    pane->docs = g_list_remove (pane->docs, doc);
    /* let go of the buffer before its page is destroyed */
    super_files_editor_search_set_view (SUPER_FILES_EDITOR_SEARCH (pane->search), NULL);
    if (n >= 0) {
        gtk_notebook_remove_page (GTK_NOTEBOOK (pane->notebook), n);   /* destroys the page and its widgets */
    }
    update_tab_labels (pane);
    doc_unref (doc);
    {
        Doc *cur = current_doc (pane);

        if (cur != NULL) {
            super_files_editor_search_set_view (SUPER_FILES_EDITOR_SEARCH (pane->search), GTK_SOURCE_VIEW (cur->source_view));
            super_files_editor_search_set_read_only (SUPER_FILES_EDITOR_SEARCH (pane->search), cur->read_only);
        }
    }
}

void
super_files_editor_pane_open (SuperFilesEditorPane *pane, GFile *location)
{
    Doc *doc;

    g_return_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane));
    g_return_if_fail (G_IS_FILE (location));

    /* already open: jump to its tab */
    doc = find_doc (pane, location);
    if (doc == NULL) {
        int n;

        doc = doc_new (pane);
        pane->docs = g_list_append (pane->docs, doc);
        n = gtk_notebook_append_page (GTK_NOTEBOOK (pane->notebook), doc->page, doc->tab_box);
        gtk_notebook_set_tab_reorderable (GTK_NOTEBOOK (pane->notebook), doc->page, TRUE);
        begin_load (doc, location);
        gtk_notebook_set_current_page (GTK_NOTEBOOK (pane->notebook), n);
        apply_style_scheme (pane);
    } else {
        gtk_notebook_set_current_page (GTK_NOTEBOOK (pane->notebook),
                                       gtk_notebook_page_num (GTK_NOTEBOOK (pane->notebook), doc->page));
    }
    if (gtk_widget_get_realized (doc->source_view) && gtk_widget_get_sensitive (doc->source_view)) {
        gtk_widget_grab_focus (doc->source_view);
    }
}

static void
switch_page_cb (GtkNotebook *notebook, GtkWidget *page, guint num, gpointer user_data)
{
    SuperFilesEditorPane *pane = user_data;
    Doc *doc = g_object_get_data (G_OBJECT (page), "sf-doc");

    if (doc == NULL) {
        return;
    }
    super_files_editor_search_set_view (SUPER_FILES_EDITOR_SEARCH (pane->search), GTK_SOURCE_VIEW (doc->source_view));
    super_files_editor_search_set_read_only (SUPER_FILES_EDITOR_SEARCH (pane->search), doc->read_only);
}

/* ---- queries on the current document ---- */

void
super_files_editor_pane_save (SuperFilesEditorPane *pane)
{
    Doc *doc = current_doc (pane);

    g_return_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane));
    if (doc != NULL) {
        start_save (doc, TRUE);
    }
}

gboolean
super_files_editor_pane_get_modified (SuperFilesEditorPane *pane)
{
    Doc *doc = current_doc (pane);

    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), FALSE);
    return doc != NULL && doc_modified (doc);
}

gboolean
super_files_editor_pane_is_busy (SuperFilesEditorPane *pane)
{
    Doc *doc = current_doc (pane);

    return doc != NULL && (doc->loading || doc->saving);
}

GFile *
super_files_editor_pane_get_location (SuperFilesEditorPane *pane)
{
    Doc *doc = current_doc (pane);

    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), NULL);
    return doc != NULL ? doc->location : NULL;
}

GtkTextBuffer *
super_files_editor_pane_get_buffer (SuperFilesEditorPane *pane)
{
    Doc *doc = current_doc (pane);

    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), NULL);
    return doc != NULL ? GTK_TEXT_BUFFER (doc->buffer) : NULL;
}

void
super_files_editor_pane_set_minimap (SuperFilesEditorPane *pane, gboolean show)
{
    if (pane->minimap == show) {
        return;
    }
    pane->minimap = show;
    for (GList *l = pane->docs; l != NULL; l = l->next) {
        gtk_widget_set_visible (((Doc *) l->data)->map, show);
    }
    g_signal_emit (pane, signals[MINIMAP_CHANGED], 0, show);
}

gboolean
super_files_editor_pane_get_minimap (SuperFilesEditorPane *pane)
{
    return pane->minimap;
}

SuperFilesEditorMulticursor *
super_files_editor_pane_get_multicursor (SuperFilesEditorPane *pane)
{
    Doc *doc = current_doc (pane);

    return doc != NULL ? doc->mc : NULL;
}

void
super_files_editor_pane_focus_editor (SuperFilesEditorPane *pane)
{
    Doc *doc = current_doc (pane);

    if (doc != NULL) {
        gtk_widget_grab_focus (doc->source_view);
    }
}

GtkWidget *
super_files_editor_pane_get_search (SuperFilesEditorPane *pane)
{
    return pane->search;
}

int
super_files_editor_pane_get_n_tabs (SuperFilesEditorPane *pane)
{
    return gtk_notebook_get_n_pages (GTK_NOTEBOOK (pane->notebook));
}

int
super_files_editor_pane_get_current_tab (SuperFilesEditorPane *pane)
{
    return gtk_notebook_get_current_page (GTK_NOTEBOOK (pane->notebook));
}

void
super_files_editor_pane_set_current_tab (SuperFilesEditorPane *pane, int n)
{
    gtk_notebook_set_current_page (GTK_NOTEBOOK (pane->notebook), n);
}

GtkTextBuffer *
super_files_editor_pane_get_tab_buffer (SuperFilesEditorPane *pane, int n)
{
    Doc *doc = nth_doc (pane, n);

    return doc != NULL ? GTK_TEXT_BUFFER (doc->buffer) : NULL;
}

const char *
super_files_editor_pane_get_tab_title (SuperFilesEditorPane *pane, int n)
{
    Doc *doc = nth_doc (pane, n);

    return doc != NULL ? gtk_label_get_text (GTK_LABEL (doc->tab_label)) : NULL;
}

void
super_files_editor_pane_next_tab (SuperFilesEditorPane *pane, gboolean forward)
{
    GtkNotebook *nb = GTK_NOTEBOOK (pane->notebook);
    int n = gtk_notebook_get_n_pages (nb);
    int cur = gtk_notebook_get_current_page (nb);

    if (n > 1) {
        gtk_notebook_set_current_page (nb, (cur + (forward ? 1 : n - 1)) % n);
    }
}

/* ---- closing ---- */

gboolean
super_files_editor_pane_confirm_close (SuperFilesEditorPane *pane)
{
    Doc *doc = current_doc (pane);

    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), TRUE);
    return doc == NULL || confirm_doc (doc);
}

/* One question for every unsaved tab: Save All / Close without Saving / Cancel */
gboolean
super_files_editor_pane_confirm_close_all (SuperFilesEditorPane *pane)
{
    GList *dirty = NULL;
    GString *names = g_string_new (NULL);
    gboolean ok = TRUE;

    g_return_val_if_fail (SUPER_FILES_IS_EDITOR_PANE (pane), TRUE);
    for (GList *l = pane->docs; l != NULL; l = l->next) {
        Doc *doc = l->data;

        if (doc_modified (doc) && doc->location != NULL) {
            g_autofree char *name = doc_unique_name (doc);

            dirty = g_list_append (dirty, doc);
            g_string_append_printf (names, "%s%s", names->len > 0 ? "\n" : "", name);
        }
    }
    if (dirty != NULL && dirty->next == NULL) {
        ok = confirm_doc (dirty->data);
    } else if (dirty != NULL) {
        SuperFilesEditorChoice choice = run_prompt (pane, SUPER_FILES_EDITOR_PROMPT_CLOSE_ALL, names->str);

        if (choice == SUPER_FILES_EDITOR_CHOICE_SAVE) {
            for (GList *l = dirty; l != NULL && ok; l = l->next) {
                ok = save_sync (l->data);
            }
        } else {
            ok = (choice == SUPER_FILES_EDITOR_CHOICE_DISCARD);
        }
    }
    g_list_free (dirty);
    g_string_free (names, TRUE);
    return ok;
}

/* Drop every tab (after the window confirmed) */
void
super_files_editor_pane_close_all (SuperFilesEditorPane *pane)
{
    while (pane->docs != NULL) {
        remove_doc (pane, pane->docs->data);
    }
}

/* ---- widget ---- */

static gboolean
view_key_press_cb (GtkWidget *widget, GdkEventKey *event, gpointer user_data)
{
    SuperFilesEditorPane *pane = user_data;
    Doc *doc = current_doc (pane);
    guint state = event->state & gtk_accelerator_get_default_mod_mask ();
    gboolean ctrl = (state & GDK_CONTROL_MASK) != 0;
    gboolean shift = (state & GDK_SHIFT_MASK) != 0;

    if (doc == NULL) {
        return FALSE;
    }
    if (state == GDK_CONTROL_MASK && (event->keyval == GDK_KEY_s || event->keyval == GDK_KEY_S)) {
        super_files_editor_pane_save (pane);
        return TRUE;
    }
    if (state == (GDK_CONTROL_MASK | GDK_SHIFT_MASK) && (event->keyval == GDK_KEY_m || event->keyval == GDK_KEY_M)) {
        super_files_editor_pane_set_minimap (pane, !pane->minimap);
        return TRUE;
    }
    /* multiple cursors: Ctrl+D, Alt+Shift+Up/Down, and every editing key once there are extra cursors.
     * The window's own Ctrl+D (bookmark) never fires while typing here. */
    if (widget == doc->source_view && doc->location != NULL && !doc->loading &&
        super_files_editor_multicursor_handle_key (doc->mc, event)) {
        return TRUE;
    }
    /* Ctrl+W closes the tab when the focus is in the editor (the window keeps Ctrl+W otherwise) */
    if (state == GDK_CONTROL_MASK && (event->keyval == GDK_KEY_w || event->keyval == GDK_KEY_W)) {
        super_files_editor_pane_close_tab (pane, gtk_notebook_page_num (GTK_NOTEBOOK (pane->notebook), doc->page));
        return TRUE;
    }
    if (ctrl && (event->keyval == GDK_KEY_Tab || event->keyval == GDK_KEY_ISO_Left_Tab) &&
        (state & ~(GDK_CONTROL_MASK | GDK_SHIFT_MASK)) == 0) {
        super_files_editor_pane_next_tab (pane, !(shift || event->keyval == GDK_KEY_ISO_Left_Tab));
        return TRUE;
    }
    if (state == GDK_CONTROL_MASK && (event->keyval == GDK_KEY_Page_Down || event->keyval == GDK_KEY_Page_Up)) {
        super_files_editor_pane_next_tab (pane, event->keyval == GDK_KEY_Page_Down);
        return TRUE;
    }
    if (event->keyval == GDK_KEY_Escape && gtk_widget_get_visible (pane->search) && state == 0) {
        super_files_editor_search_close (SUPER_FILES_EDITOR_SEARCH (pane->search));
        return TRUE;
    }
    if (doc->location != NULL && !doc->loading) {
        SuperFilesEditorSearch *search = SUPER_FILES_EDITOR_SEARCH (pane->search);

        if (state == GDK_CONTROL_MASK) {
            if (event->keyval == GDK_KEY_f || event->keyval == GDK_KEY_F) {
                super_files_editor_multicursor_clear (doc->mc);   /* the bar takes the keys: no silent extra carets */
                super_files_editor_search_show (search, FALSE);
                return TRUE;
            }
            if (event->keyval == GDK_KEY_h || event->keyval == GDK_KEY_H) {
                super_files_editor_multicursor_clear (doc->mc);
                super_files_editor_search_show (search, TRUE);
                return TRUE;
            }
        }
        if (event->keyval == GDK_KEY_F3 && (state == 0 || state == GDK_SHIFT_MASK)) {
            super_files_editor_multicursor_clear (doc->mc);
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

    while (pane->docs != NULL) {
        Doc *doc = pane->docs->data;

        doc->closed = TRUE;
        doc_cancel (doc);
        pane->docs = g_list_remove (pane->docs, doc);
        doc_unref (doc);
    }
    if (pane->tab_css != NULL) {
        gtk_style_context_remove_provider_for_screen (gdk_screen_get_default (), GTK_STYLE_PROVIDER (pane->tab_css));
    }
    g_clear_object (&pane->tab_css);
    g_clear_object (&pane->css);
    G_OBJECT_CLASS (super_files_editor_pane_parent_class)->dispose (object);
}

static void
super_files_editor_pane_class_init (SuperFilesEditorPaneClass *klass)
{
    G_OBJECT_CLASS (klass)->dispose = super_files_editor_pane_dispose;

    signals[CLOSE_REQUEST] = g_signal_new ("close-request", G_TYPE_FROM_CLASS (klass),
                                           G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                           G_TYPE_NONE, 0);
    signals[MESSAGE] = g_signal_new ("message", G_TYPE_FROM_CLASS (klass),
                                     G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                     G_TYPE_NONE, 1, G_TYPE_STRING);
    signals[MINIMAP_CHANGED] = g_signal_new ("minimap-changed", G_TYPE_FROM_CLASS (klass),
                                             G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                             G_TYPE_NONE, 1, G_TYPE_BOOLEAN);
    signals[SAVED] = g_signal_new ("saved", G_TYPE_FROM_CLASS (klass),
                                   G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                   G_TYPE_NONE, 0);
}

static void
super_files_editor_pane_init (SuperFilesEditorPane *pane)
{
    GtkWidget *close_button;

    gtk_orientable_set_orientation (GTK_ORIENTABLE (pane), GTK_ORIENTATION_VERTICAL);
    pane->css = gtk_css_provider_new ();
    pane->tab_css = gtk_css_provider_new ();

    pane->notebook = gtk_notebook_new ();
    gtk_notebook_set_scrollable (GTK_NOTEBOOK (pane->notebook), TRUE);   /* many tabs scroll */
    gtk_notebook_set_show_border (GTK_NOTEBOOK (pane->notebook), FALSE);
    gtk_notebook_popup_enable (GTK_NOTEBOOK (pane->notebook));         /* right click on the strip: list of tabs */
    gtk_style_context_add_class (gtk_widget_get_style_context (pane->notebook), "sf-tabs");
    gtk_style_context_add_provider_for_screen (gdk_screen_get_default (), GTK_STYLE_PROVIDER (pane->tab_css),
                                               GTK_STYLE_PROVIDER_PRIORITY_APPLICATION + 1);
    /* close the whole editor */
    close_button = gtk_button_new_from_icon_name ("window-close-symbolic", GTK_ICON_SIZE_MENU);
    gtk_button_set_relief (GTK_BUTTON (close_button), GTK_RELIEF_NONE);
    gtk_widget_set_tooltip_text (close_button, _("Close editor"));
    g_signal_connect (close_button, "clicked", G_CALLBACK (close_clicked_cb), pane);
    gtk_widget_show (close_button);
    gtk_notebook_set_action_widget (GTK_NOTEBOOK (pane->notebook), close_button, GTK_PACK_END);
    g_signal_connect (pane->notebook, "switch-page", G_CALLBACK (switch_page_cb), pane);

    pane->search = super_files_editor_search_new ();
    /* Ctrl+S / Ctrl+W / Ctrl+F / F3 also work while the focus is on the bar's widgets */
    g_signal_connect_after (pane->search, "key-press-event", G_CALLBACK (view_key_press_cb), pane);
    g_signal_connect (pane, "style-updated", G_CALLBACK (style_updated_cb), pane);
    g_signal_connect (pane, "map", G_CALLBACK (style_updated_cb), pane);
    g_signal_connect_object (gtk_settings_get_default (), "notify::gtk-theme-name",
                             G_CALLBACK (theme_changed_cb), pane, 0);

    gtk_box_pack_start (GTK_BOX (pane), pane->notebook, TRUE, TRUE, 0);
    gtk_box_pack_start (GTK_BOX (pane), pane->search, FALSE, FALSE, 2);

    /* Show the children but not the pane itself: the window shows it on F4. */
    gtk_widget_show_all (pane->notebook);
}

GtkWidget *
super_files_editor_pane_new (void)
{
    return g_object_new (SUPER_FILES_TYPE_EDITOR_PANE, NULL);
}
