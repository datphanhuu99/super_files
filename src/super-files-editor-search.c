/* super-files-editor-search.c - find / replace bar for the embedded editor */

#include <config.h>
#include "super-files-editor-search.h"
#include <glib/gi18n.h>
#include <string.h>

struct _SuperFilesEditorSearch {
    GtkBox parent;

    GtkWidget *search_entry;
    GtkWidget *replace_row;
    GtkWidget *replace_entry;
    GtkWidget *status_label;
    GtkWidget *case_check;
    GtkWidget *regex_check;
    GtkWidget *word_check;
    GtkWidget *replace_button;
    GtkWidget *replace_all_button;

    GtkSourceView *view;
    GtkSourceBuffer *buffer;
    GtkSourceSearchSettings *settings;
    GtkSourceSearchContext *context;
    gulong count_id, error_id, mark_id;
    gboolean read_only;
    gboolean replace_mode;
    gboolean after_replace;  /* last action was Replace All: 0 matches left is expected, not an error */
    guint flash_id;      /* "Replaced N" message timer */
};

G_DEFINE_TYPE (SuperFilesEditorSearch, super_files_editor_search, GTK_TYPE_BOX)

static void
get_cursor_range (SuperFilesEditorSearch *search, GtkTextIter *start, GtkTextIter *end)
{
    GtkTextBuffer *buf = GTK_TEXT_BUFFER (search->buffer);

    if (!gtk_text_buffer_get_selection_bounds (buf, start, end)) {
        gtk_text_buffer_get_iter_at_mark (buf, start, gtk_text_buffer_get_insert (buf));
        *end = *start;
    }
}

static void
update_status (SuperFilesEditorSearch *search)
{
    GtkStyleContext *ctx = gtk_widget_get_style_context (search->search_entry);
    g_autofree char *text = NULL;
    GError *error = NULL;

    if (search->context == NULL || search->flash_id != 0) {
        return;
    }
    error = gtk_source_search_context_get_regex_error (search->context);
    if (error != NULL) {
        gtk_style_context_add_class (ctx, "error");
        gtk_label_set_text (GTK_LABEL (search->status_label), _("Invalid regex"));
        gtk_widget_set_tooltip_text (search->status_label, error->message);
        g_error_free (error);
        return;
    }
    gtk_widget_set_tooltip_text (search->status_label, NULL);

    if (gtk_entry_get_text_length (GTK_ENTRY (search->search_entry)) == 0) {
        gtk_style_context_remove_class (ctx, "error");
        gtk_label_set_text (GTK_LABEL (search->status_label), "");
        return;
    }
    {
        int total = gtk_source_search_context_get_occurrences_count (search->context);

        if (total < 0) {
            text = g_strdup ("…");
            gtk_style_context_remove_class (ctx, "error");
        } else if (total == 0 && search->after_replace) {
            text = g_strdup (_("0 results"));   /* neutral: everything was replaced */
            gtk_style_context_remove_class (ctx, "error");
        } else if (total == 0) {
            text = g_strdup (_("No results"));
            gtk_style_context_add_class (ctx, "error");
        } else {
            GtkTextIter s, e;
            int pos;

            get_cursor_range (search, &s, &e);
            pos = gtk_source_search_context_get_occurrence_position (search->context, &s, &e);
            if (pos <= 0 && total == 1) {
                pos = 1;    /* "1/1" in both states, not "1 result" vs "1/1" */
            }
            if (pos > 0) {
                text = g_strdup_printf ("%d/%d", pos, total);
            } else {
                text = g_strdup_printf (ngettext ("%d result", "%d results", total), total);
            }
            gtk_style_context_remove_class (ctx, "error");
        }
    }
    gtk_label_set_text (GTK_LABEL (search->status_label), text);
}

const char *
super_files_editor_search_get_status (SuperFilesEditorSearch *search)
{
    return gtk_label_get_text (GTK_LABEL (search->status_label));
}

static void
context_changed_cb (GObject *obj, GParamSpec *pspec, gpointer user_data)
{
    update_status (user_data);
}

static void
mark_set_cb (GtkTextBuffer *buffer, GtkTextIter *iter, GtkTextMark *mark, gpointer user_data)
{
    if (mark == gtk_text_buffer_get_insert (buffer) || mark == gtk_text_buffer_get_selection_bound (buffer)) {
        update_status (user_data);
    }
}

static void
select_match (SuperFilesEditorSearch *search, const GtkTextIter *s, const GtkTextIter *e)
{
    GtkTextBuffer *buf = GTK_TEXT_BUFFER (search->buffer);

    gtk_text_buffer_select_range (buf, s, e);
    gtk_text_view_scroll_to_mark (GTK_TEXT_VIEW (search->view), gtk_text_buffer_get_insert (buf),
                                  0.1, FALSE, 0, 0);
}

static gboolean
jump (SuperFilesEditorSearch *search, gboolean forward, gboolean from_start)
{
    GtkTextIter cs, ce, ms, me;
    gboolean found;

    if (search->context == NULL || gtk_entry_get_text_length (GTK_ENTRY (search->search_entry)) == 0) {
        return FALSE;
    }
    get_cursor_range (search, &cs, &ce);
    if (forward) {
        found = gtk_source_search_context_forward (search->context, from_start ? &cs : &ce, &ms, &me, NULL);
    } else {
        found = gtk_source_search_context_backward (search->context, &cs, &ms, &me, NULL);
    }
    if (found) {
        select_match (search, &ms, &me);
    }
    return found;
}

void
super_files_editor_search_next (SuperFilesEditorSearch *search)
{
    jump (search, TRUE, FALSE);
}

void
super_files_editor_search_previous (SuperFilesEditorSearch *search)
{
    jump (search, FALSE, FALSE);
}

static void
search_entry_changed_cb (GtkEditable *entry, gpointer user_data)
{
    SuperFilesEditorSearch *search = user_data;
    const char *text = gtk_entry_get_text (GTK_ENTRY (entry));

    g_clear_handle_id (&search->flash_id, g_source_remove);
    search->after_replace = FALSE;
    gtk_source_search_settings_set_search_text (search->settings, *text != '\0' ? text : NULL);
    jump (search, TRUE, TRUE);   /* incremental: nearest match from the cursor */
    update_status (search);
}

static void
option_toggled_cb (GtkToggleButton *button, gpointer user_data)
{
    SuperFilesEditorSearch *search = user_data;

    search->after_replace = FALSE;
    gtk_source_search_settings_set_case_sensitive (search->settings,
        gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (search->case_check)));
    gtk_source_search_settings_set_regex_enabled (search->settings,
        gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (search->regex_check)));
    gtk_source_search_settings_set_at_word_boundaries (search->settings,
        gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (search->word_check)));
    jump (search, TRUE, TRUE);
    update_status (search);
}

static gboolean
bar_key_press_cb (GtkWidget *widget, GdkEventKey *event, gpointer user_data)
{
    SuperFilesEditorSearch *search = user_data;
    guint state = event->state & gtk_accelerator_get_default_mod_mask ();
    gboolean shift = (state & GDK_SHIFT_MASK) != 0;
    GtkWidget *toplevel = gtk_widget_get_toplevel (widget);
    gboolean in_replace = (widget == search->replace_entry) ||
        (GTK_IS_WINDOW (toplevel) && gtk_window_get_focus (GTK_WINDOW (toplevel)) == search->replace_entry);

    switch (event->keyval) {
    case GDK_KEY_Escape:
        super_files_editor_search_close (search);
        return TRUE;
    case GDK_KEY_Return:
    case GDK_KEY_KP_Enter:
    case GDK_KEY_ISO_Enter:
        /* a focused button (Replace / Replace All) activates itself */
        if (GTK_IS_WINDOW (toplevel) && GTK_IS_BUTTON (gtk_window_get_focus (GTK_WINDOW (toplevel)))) {
            return FALSE;
        }
        if (in_replace) {
            super_files_editor_search_replace_one (search);
        } else if (shift) {
            super_files_editor_search_previous (search);
        } else {
            super_files_editor_search_next (search);
        }
        return TRUE;
    case GDK_KEY_F3:
        if (shift) {
            super_files_editor_search_previous (search);
        } else {
            super_files_editor_search_next (search);
        }
        return TRUE;
    case GDK_KEY_ISO_Left_Tab:
        return FALSE;
    default:
        break;
    }
    if ((state & GDK_CONTROL_MASK) && (event->keyval == GDK_KEY_f || event->keyval == GDK_KEY_F)) {
        super_files_editor_search_show (search, search->replace_mode);
        return TRUE;
    }
    if ((state & GDK_CONTROL_MASK) && (event->keyval == GDK_KEY_h || event->keyval == GDK_KEY_H)) {
        super_files_editor_search_show (search, TRUE);
        return TRUE;
    }
    return FALSE;
}

static void
disconnect_buffer (SuperFilesEditorSearch *search)
{
    if (search->context != NULL) {
        g_clear_signal_handler (&search->count_id, search->context);
        g_clear_signal_handler (&search->error_id, search->context);
    }
    if (search->buffer != NULL) {
        g_clear_signal_handler (&search->mark_id, search->buffer);
    }
}

void
super_files_editor_search_set_view (SuperFilesEditorSearch *search, GtkSourceView *view)
{
    GtkSourceBuffer *buffer;
    GtkSourceSearchContext *ctx;

    disconnect_buffer (search);
    if (view == NULL) {          /* last tab closed: let go of the document */
        search->view = NULL;
        search->buffer = NULL;
        search->context = NULL;
        gtk_widget_hide (GTK_WIDGET (search));
        return;
    }
    buffer = GTK_SOURCE_BUFFER (gtk_text_view_get_buffer (GTK_TEXT_VIEW (view)));
    search->view = view;
    search->buffer = buffer;

    /* one context per buffer (= per document / tab), kept on the buffer */
    ctx = g_object_get_data (G_OBJECT (buffer), "sf-search-context");
    if (ctx == NULL) {
        ctx = gtk_source_search_context_new (buffer, search->settings);
        g_object_set_data_full (G_OBJECT (buffer), "sf-search-context", ctx, g_object_unref);
    }
    search->context = ctx;
    gtk_source_search_context_set_highlight (ctx, gtk_widget_get_visible (GTK_WIDGET (search)));
    search->count_id = g_signal_connect (ctx, "notify::occurrences-count", G_CALLBACK (context_changed_cb), search);
    search->error_id = g_signal_connect (ctx, "notify::regex-error", G_CALLBACK (context_changed_cb), search);
    search->mark_id = g_signal_connect (buffer, "mark-set", G_CALLBACK (mark_set_cb), search);
    update_status (search);
}

static void
apply_replace_visibility (SuperFilesEditorSearch *search)
{
    gtk_widget_set_visible (search->replace_row, search->replace_mode);
    gtk_widget_set_sensitive (search->replace_row, !search->read_only);
    gtk_widget_set_tooltip_text (search->replace_row,
                                 search->read_only ? _("This file is read only, nothing can be replaced.") : NULL);
}

void
super_files_editor_search_set_read_only (SuperFilesEditorSearch *search, gboolean read_only)
{
    search->read_only = read_only;
    apply_replace_visibility (search);
}

void
super_files_editor_search_show (SuperFilesEditorSearch *search, gboolean with_replace)
{
    GtkTextIter s, e;

    if (search->buffer == NULL) {
        return;
    }
    search->replace_mode = with_replace;
    apply_replace_visibility (search);
    gtk_source_search_context_set_highlight (search->context, TRUE);
    gtk_widget_show (GTK_WIDGET (search));

    /* a single-line selection becomes the pattern */
    if (gtk_text_buffer_get_selection_bounds (GTK_TEXT_BUFFER (search->buffer), &s, &e) &&
        gtk_text_iter_get_line (&s) == gtk_text_iter_get_line (&e)) {
        g_autofree char *sel = gtk_text_iter_get_text (&s, &e);

        if (*sel != '\0') {
            gtk_entry_set_text (GTK_ENTRY (search->search_entry), sel);
        }
    }
    if (with_replace && !search->read_only) {
        gtk_widget_grab_focus (search->replace_entry);
        gtk_editable_select_region (GTK_EDITABLE (search->replace_entry), 0, -1);
    } else {
        gtk_widget_grab_focus (search->search_entry);
        gtk_editable_select_region (GTK_EDITABLE (search->search_entry), 0, -1);
    }
    update_status (search);
}

void
super_files_editor_search_close (SuperFilesEditorSearch *search)
{
    gtk_widget_hide (GTK_WIDGET (search));
    if (search->context != NULL) {
        gtk_source_search_context_set_highlight (search->context, FALSE);
    }
    if (search->view != NULL) {
        gtk_widget_grab_focus (GTK_WIDGET (search->view));
    }
}

GtkSourceSearchSettings *
super_files_editor_search_get_settings (SuperFilesEditorSearch *search)
{
    return search->settings;
}

GtkSourceSearchContext *
super_files_editor_search_get_context (SuperFilesEditorSearch *search)
{
    return search->context;
}

void
super_files_editor_search_set_text (SuperFilesEditorSearch *search, const char *text)
{
    gtk_entry_set_text (GTK_ENTRY (search->search_entry), text);
}

void
super_files_editor_search_set_replacement (SuperFilesEditorSearch *search, const char *text)
{
    gtk_entry_set_text (GTK_ENTRY (search->replace_entry), text);
}

void
super_files_editor_search_replace_one (SuperFilesEditorSearch *search)
{
    GtkTextIter s, e;
    GError *error = NULL;
    const char *rep = gtk_entry_get_text (GTK_ENTRY (search->replace_entry));

    if (search->read_only || search->context == NULL) {
        return;
    }
    /* the current selection must be a match; otherwise just move to the next one */
    if (!gtk_text_buffer_get_selection_bounds (GTK_TEXT_BUFFER (search->buffer), &s, &e) ||
        gtk_source_search_context_get_occurrence_position (search->context, &s, &e) <= 0) {
        jump (search, TRUE, TRUE);
        return;
    }
    gtk_source_search_context_replace (search->context, &s, &e, rep, -1, &error);
    if (error != NULL) {
        gtk_label_set_text (GTK_LABEL (search->status_label), error->message);
        g_error_free (error);
        return;
    }
    jump (search, TRUE, TRUE);
    update_status (search);
}

static gboolean
flash_done_cb (gpointer user_data)
{
    SuperFilesEditorSearch *search = user_data;

    search->flash_id = 0;
    update_status (search);
    return G_SOURCE_REMOVE;
}

void
super_files_editor_search_replace_all (SuperFilesEditorSearch *search)
{
    GError *error = NULL;
    const char *rep = gtk_entry_get_text (GTK_ENTRY (search->replace_entry));

    if (search->read_only || search->context == NULL) {
        return;
    }
    int before = gtk_source_search_context_get_occurrences_count (search->context);

    /* replace_all runs as a single user action: one undo step */
    gtk_source_search_context_replace_all (search->context, rep, -1, &error);
    if (error != NULL) {
        gtk_label_set_text (GTK_LABEL (search->status_label), error->message);
        g_error_free (error);
        return;
    }
    search->after_replace = TRUE;
    if (before > 0) {
        g_autofree char *msg = g_strdup_printf (ngettext ("Replaced %d match", "Replaced %d matches", before), before);

        gtk_style_context_remove_class (gtk_widget_get_style_context (search->search_entry), "error");
        gtk_label_set_text (GTK_LABEL (search->status_label), msg);
        g_clear_handle_id (&search->flash_id, g_source_remove);
        search->flash_id = g_timeout_add_seconds (3, flash_done_cb, search);
    } else {
        update_status (search);
    }
}

static void
prev_clicked_cb (GtkButton *b, gpointer data) { super_files_editor_search_previous (data); }
static void
next_clicked_cb (GtkButton *b, gpointer data) { super_files_editor_search_next (data); }
static void
close_clicked_cb (GtkButton *b, gpointer data) { super_files_editor_search_close (data); }
static void
focus_view (SuperFilesEditorSearch *search)
{
    if (search->view != NULL) {
        gtk_widget_grab_focus (GTK_WIDGET (search->view));   /* so Ctrl+Z undoes right away */
    }
}
static void
replace_clicked_cb (GtkButton *b, gpointer data) { super_files_editor_search_replace_one (data); focus_view (data); }
static void
replace_all_clicked_cb (GtkButton *b, gpointer data) { super_files_editor_search_replace_all (data); focus_view (data); }

static void
super_files_editor_search_dispose (GObject *object)
{
    SuperFilesEditorSearch *search = SUPER_FILES_EDITOR_SEARCH (object);

    g_clear_handle_id (&search->flash_id, g_source_remove);
    disconnect_buffer (search);
    search->context = NULL;
    search->buffer = NULL;
    g_clear_object (&search->settings);
    G_OBJECT_CLASS (super_files_editor_search_parent_class)->dispose (object);
}

static void
super_files_editor_search_class_init (SuperFilesEditorSearchClass *klass)
{
    G_OBJECT_CLASS (klass)->dispose = super_files_editor_search_dispose;
}

static GtkWidget *
tool_button (const char *icon, const char *tip, GCallback cb, gpointer data)
{
    GtkWidget *b = gtk_button_new_from_icon_name (icon, GTK_ICON_SIZE_MENU);

    gtk_button_set_relief (GTK_BUTTON (b), GTK_RELIEF_NONE);
    gtk_widget_set_focus_on_click (b, FALSE);   /* Ctrl+A / Ctrl+Z keep going to the editor */
    gtk_widget_set_can_focus (b, FALSE);        /* Tab goes Find -> Replace */
    gtk_widget_set_tooltip_text (b, tip);
    g_signal_connect (b, "clicked", cb, data);
    return b;
}

static GtkWidget *
option_check (SuperFilesEditorSearch *search, const char *label, const char *tip)
{
    GtkWidget *c = gtk_toggle_button_new_with_label (label);

    gtk_button_set_relief (GTK_BUTTON (c), GTK_RELIEF_NONE);
    gtk_widget_set_focus_on_click (c, FALSE);
    gtk_widget_set_can_focus (c, FALSE);
    gtk_widget_set_tooltip_text (c, tip);
    g_signal_connect (c, "toggled", G_CALLBACK (option_toggled_cb), search);
    return c;
}

static void
super_files_editor_search_init (SuperFilesEditorSearch *search)
{
    GtkWidget *row, *opts, *right_find, *right_repl, *done;
    GtkSizeGroup *group;

    gtk_orientable_set_orientation (GTK_ORIENTABLE (search), GTK_ORIENTATION_VERTICAL);
    gtk_box_set_spacing (GTK_BOX (search), 2);
    gtk_widget_set_margin_start (GTK_WIDGET (search), 4);
    gtk_widget_set_margin_end (GTK_WIDGET (search), 4);
    gtk_widget_set_margin_bottom (GTK_WIDGET (search), 2);
    gtk_widget_set_no_show_all (GTK_WIDGET (search), TRUE);
    /* keys pressed on the buttons / toggles bubble up here: Esc must still close */
    g_signal_connect (search, "key-press-event", G_CALLBACK (bar_key_press_cb), search);

    search->settings = gtk_source_search_settings_new ();
    gtk_source_search_settings_set_wrap_around (search->settings, TRUE);
    gtk_source_search_settings_set_case_sensitive (search->settings, FALSE);

    /* Find and Replace entries get the same width: their right-hand parts share a size group */
    group = gtk_size_group_new (GTK_SIZE_GROUP_HORIZONTAL);

    row = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 2);
    search->search_entry = gtk_search_entry_new ();
    gtk_widget_set_hexpand (search->search_entry, TRUE);
    gtk_entry_set_placeholder_text (GTK_ENTRY (search->search_entry), _("Find"));
    gtk_entry_set_width_chars (GTK_ENTRY (search->search_entry), 4);
    g_signal_connect (search->search_entry, "changed", G_CALLBACK (search_entry_changed_cb), search);
    g_signal_connect (search->search_entry, "key-press-event", G_CALLBACK (bar_key_press_cb), search);
    gtk_box_pack_start (GTK_BOX (row), search->search_entry, TRUE, TRUE, 0);

    right_find = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_size_group_add_widget (group, right_find);
    search->status_label = gtk_label_new ("");
    gtk_label_set_width_chars (GTK_LABEL (search->status_label), 12);   /* small: the bar must not widen the pane */
    gtk_label_set_max_width_chars (GTK_LABEL (search->status_label), 18);
    gtk_label_set_ellipsize (GTK_LABEL (search->status_label), PANGO_ELLIPSIZE_END);
    gtk_box_pack_start (GTK_BOX (right_find), search->status_label, FALSE, FALSE, 4);
    gtk_box_pack_start (GTK_BOX (right_find), tool_button ("go-up-symbolic", _("Previous match (Shift+Enter)"),
                                                           G_CALLBACK (prev_clicked_cb), search), FALSE, FALSE, 0);
    gtk_box_pack_start (GTK_BOX (right_find), tool_button ("go-down-symbolic", _("Next match (Enter)"),
                                                           G_CALLBACK (next_clicked_cb), search), FALSE, FALSE, 0);
    search->case_check = option_check (search, "Aa", _("Match case"));
    search->word_check = option_check (search, "\\b", _("Whole word"));
    search->regex_check = option_check (search, ".*", _("Regular expression"));
    /* the options go on their own row so the bar stays narrow (it must not widen the pane) */
    opts = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_box_pack_start (GTK_BOX (opts), search->case_check, FALSE, FALSE, 0);
    gtk_box_pack_start (GTK_BOX (opts), search->word_check, FALSE, FALSE, 0);
    gtk_box_pack_start (GTK_BOX (opts), search->regex_check, FALSE, FALSE, 0);
    done = gtk_button_new_with_label (_("Done"));
    gtk_button_set_relief (GTK_BUTTON (done), GTK_RELIEF_NONE);
    gtk_widget_set_focus_on_click (done, FALSE);
    gtk_widget_set_can_focus (done, FALSE);
    gtk_widget_set_tooltip_text (done, _("Close the find bar (Esc)"));
    g_signal_connect (done, "clicked", G_CALLBACK (close_clicked_cb), search);
    gtk_box_pack_start (GTK_BOX (right_find), done, FALSE, FALSE, 0);
    gtk_box_pack_start (GTK_BOX (row), right_find, FALSE, FALSE, 0);
    gtk_box_pack_start (GTK_BOX (search), row, FALSE, FALSE, 0);
    gtk_box_pack_start (GTK_BOX (search), opts, FALSE, FALSE, 0);

    search->replace_row = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 2);
    search->replace_entry = gtk_entry_new ();
    gtk_widget_set_hexpand (search->replace_entry, TRUE);
    gtk_entry_set_placeholder_text (GTK_ENTRY (search->replace_entry), _("Replace with"));
    gtk_entry_set_width_chars (GTK_ENTRY (search->replace_entry), 4);
    g_signal_connect (search->replace_entry, "key-press-event", G_CALLBACK (bar_key_press_cb), search);
    gtk_box_pack_start (GTK_BOX (search->replace_row), search->replace_entry, TRUE, TRUE, 0);
    right_repl = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 2);
    gtk_size_group_add_widget (group, right_repl);
    g_object_unref (group);
    search->replace_button = gtk_button_new_with_label (_("Replace"));
    gtk_widget_set_focus_on_click (search->replace_button, FALSE);
    g_signal_connect (search->replace_button, "clicked", G_CALLBACK (replace_clicked_cb), search);
    search->replace_all_button = gtk_button_new_with_label (_("Replace All"));
    gtk_widget_set_focus_on_click (search->replace_all_button, FALSE);
    g_signal_connect (search->replace_all_button, "clicked", G_CALLBACK (replace_all_clicked_cb), search);
    gtk_box_pack_start (GTK_BOX (right_repl), search->replace_button, TRUE, TRUE, 0);
    gtk_box_pack_start (GTK_BOX (right_repl), search->replace_all_button, TRUE, TRUE, 0);
    gtk_box_pack_start (GTK_BOX (search->replace_row), right_repl, FALSE, FALSE, 0);
    gtk_box_pack_start (GTK_BOX (search), search->replace_row, FALSE, FALSE, 0);

    gtk_widget_show_all (row);
    gtk_widget_show_all (opts);
    gtk_widget_show_all (search->replace_row);
    gtk_widget_hide (search->replace_row);
}

GtkWidget *
super_files_editor_search_new (void)
{
    return g_object_new (SUPER_FILES_TYPE_EDITOR_SEARCH, NULL);
}
