/* Tests for SuperFilesEditorPane: load, modify marker, save, refuse binary/large.
 * Needs a display (run under xvfb-run); skipped otherwise. */
#include <config.h>
#include <gtk/gtk.h>
#include <glib/gstdio.h>
#include <string.h>
#include <unistd.h>
#include "super-files-editor-pane.h"
#include "super-files-editor-search.h"
#include "super-files-editor-multicursor.h"

static void
spin (void)
{
    while (g_main_context_pending (NULL)) {
        g_main_context_iteration (NULL, FALSE);
    }
}

static void
wait_until_loaded (SuperFilesEditorPane *pane, gint64 ms)
{
    gint64 end = g_get_monotonic_time () + ms * 1000;
    while (g_get_monotonic_time () < end) {
        g_main_context_iteration (NULL, FALSE);
        if (gtk_text_buffer_get_char_count (super_files_editor_pane_get_buffer (pane)) > 0) {
            return;
        }
        g_usleep (2000);
    }
}

static void
test_load_edit_save (void)
{
    g_autofree char *path = NULL;
    g_autoptr(GFile) file = NULL;
    g_autofree char *contents = NULL;
    GtkWidget *pane = super_files_editor_pane_new ();
    GtkTextBuffer *buf;
    int fd = g_file_open_tmp ("sfeditorXXXXXX.c", &path, NULL);

    close (fd);
    g_file_set_contents (path, "int main(void) { return 0; }\n", -1, NULL);
    file = g_file_new_for_path (path);
    g_object_ref_sink (pane);

    super_files_editor_pane_open (SUPER_FILES_EDITOR_PANE (pane), file);
    wait_until_loaded (SUPER_FILES_EDITOR_PANE (pane), 3000);
    buf = super_files_editor_pane_get_buffer (SUPER_FILES_EDITOR_PANE (pane));
    g_assert_cmpint (gtk_text_buffer_get_char_count (buf), >, 0);
    g_assert_false (super_files_editor_pane_get_modified (SUPER_FILES_EDITOR_PANE (pane)));

    gtk_text_buffer_insert_at_cursor (buf, "// hi\n", -1);
    g_assert_true (super_files_editor_pane_get_modified (SUPER_FILES_EDITOR_PANE (pane)));

    super_files_editor_pane_save (SUPER_FILES_EDITOR_PANE (pane));
    for (int i = 0; i < 500 && super_files_editor_pane_get_modified (SUPER_FILES_EDITOR_PANE (pane)); i++) {
        g_main_context_iteration (NULL, FALSE);
        g_usleep (2000);
    }
    g_assert_false (super_files_editor_pane_get_modified (SUPER_FILES_EDITOR_PANE (pane)));
    g_file_get_contents (path, &contents, NULL, NULL);
    g_assert_nonnull (strstr (contents, "// hi"));
    g_assert_nonnull (strstr (contents, "return 0;"));

    g_object_unref (pane);
    g_unlink (path);
}

static GtkWidget *
open_temp (const char *content, char **path_out)
{
    GtkWidget *pane = super_files_editor_pane_new ();
    g_autoptr(GFile) file = NULL;
    int fd = g_file_open_tmp ("sfeditorXXXXXX.txt", path_out, NULL);

    close (fd);
    g_file_set_contents (*path_out, content, -1, NULL);
    file = g_file_new_for_path (*path_out);
    g_object_ref_sink (pane);
    super_files_editor_pane_open (SUPER_FILES_EDITOR_PANE (pane), file);
    wait_until_loaded (SUPER_FILES_EDITOR_PANE (pane), 3000);
    return pane;
}

static void
wait_idle (SuperFilesEditorPane *pane)
{
    for (int i = 0; i < 1000 && super_files_editor_pane_is_busy (pane); i++) {
        g_main_context_iteration (NULL, FALSE);
        g_usleep (2000);
    }
}

/* Text typed while the write is in flight must stay marked as unsaved. */
static void
test_modified_during_save (void)
{
    g_autofree char *path = NULL;
    GtkWidget *pane = open_temp ("one\n", &path);
    GtkTextBuffer *buf = super_files_editor_pane_get_buffer (SUPER_FILES_EDITOR_PANE (pane));

    gtk_text_buffer_insert_at_cursor (buf, "two\n", -1);
    super_files_editor_pane_save (SUPER_FILES_EDITOR_PANE (pane));
    gtk_text_buffer_insert_at_cursor (buf, "three\n", -1);   /* before the callback runs */
    wait_idle (SUPER_FILES_EDITOR_PANE (pane));
    g_assert_true (super_files_editor_pane_get_modified (SUPER_FILES_EDITOR_PANE (pane)));

    super_files_editor_pane_save (SUPER_FILES_EDITOR_PANE (pane));
    wait_idle (SUPER_FILES_EDITOR_PANE (pane));
    g_assert_false (super_files_editor_pane_get_modified (SUPER_FILES_EDITOR_PANE (pane)));

    g_object_unref (pane);
    g_unlink (path);
}

static int prompts;
static SuperFilesEditorChoice next_choice;
static SuperFilesEditorPrompt last_kind;

static SuperFilesEditorChoice
fake_prompt (SuperFilesEditorPane *pane, SuperFilesEditorPrompt kind, const char *name, gpointer data)
{
    prompts++;
    last_kind = kind;
    return next_choice;
}

/* Closing (window, tab, Ctrl+W...) with unsaved text must ask first. */
static void
test_close_asks (void)
{
    g_autofree char *path = NULL;
    GtkWidget *pane = open_temp ("abc\n", &path);
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);
    GtkTextBuffer *buf = super_files_editor_pane_get_buffer (p);

    super_files_editor_pane_set_prompt_func (p, fake_prompt, NULL);
    prompts = 0;
    g_assert_true (super_files_editor_pane_confirm_close (p));
    g_assert_cmpint (prompts, ==, 0);

    gtk_text_buffer_insert_at_cursor (buf, "x", -1);
    next_choice = SUPER_FILES_EDITOR_CHOICE_CANCEL;
    g_assert_false (super_files_editor_pane_confirm_close (p));
    g_assert_cmpint (prompts, ==, 1);
    g_assert_cmpint (last_kind, ==, SUPER_FILES_EDITOR_PROMPT_CLOSE);

    next_choice = SUPER_FILES_EDITOR_CHOICE_DISCARD;
    g_assert_true (super_files_editor_pane_confirm_close (p));

    next_choice = SUPER_FILES_EDITOR_CHOICE_SAVE;
    g_assert_true (super_files_editor_pane_confirm_close (p));
    g_assert_false (super_files_editor_pane_get_modified (p));

    g_object_unref (pane);
    g_unlink (path);
}

/* File changed on disk after loading: saving must ask, not clobber silently. */
static void
test_save_conflict (void)
{
    g_autofree char *path = NULL;
    g_autofree char *contents = NULL;
    GtkWidget *pane = open_temp ("orig\n", &path);
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);
    GtkTextBuffer *buf = super_files_editor_pane_get_buffer (p);

    super_files_editor_pane_set_prompt_func (p, fake_prompt, NULL);
    g_usleep (20000);
    g_file_set_contents (path, "changed outside\n", -1, NULL);

    gtk_text_buffer_insert_at_cursor (buf, "mine\n", -1);
    prompts = 0;
    next_choice = SUPER_FILES_EDITOR_CHOICE_CANCEL;
    super_files_editor_pane_save (p);
    wait_idle (p);
    g_assert_cmpint (prompts, ==, 1);
    g_assert_cmpint (last_kind, ==, SUPER_FILES_EDITOR_PROMPT_CONFLICT);
    g_assert_true (super_files_editor_pane_get_modified (p));
    g_file_get_contents (path, &contents, NULL, NULL);
    g_assert_cmpstr (contents, ==, "changed outside\n");

    next_choice = SUPER_FILES_EDITOR_CHOICE_SAVE;   /* overwrite */
    super_files_editor_pane_save (p);
    wait_idle (p);
    g_assert_false (super_files_editor_pane_get_modified (p));
    g_free (contents);
    g_file_get_contents (path, &contents, NULL, NULL);
    g_assert_nonnull (strstr (contents, "mine"));

    g_object_unref (pane);
    g_unlink (path);
}

/* File deleted on disk: saving must ask before creating it again. */
static void
test_save_deleted (void)
{
    g_autofree char *path = NULL;
    GtkWidget *pane = open_temp ("orig\n", &path);
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);

    super_files_editor_pane_set_prompt_func (p, fake_prompt, NULL);
    g_unlink (path);
    gtk_text_buffer_insert_at_cursor (super_files_editor_pane_get_buffer (p), "mine\n", -1);

    prompts = 0;
    next_choice = SUPER_FILES_EDITOR_CHOICE_CANCEL;
    super_files_editor_pane_save (p);
    wait_idle (p);
    g_assert_cmpint (prompts, ==, 1);
    g_assert_cmpint (last_kind, ==, SUPER_FILES_EDITOR_PROMPT_DELETED);
    g_assert_false (g_file_test (path, G_FILE_TEST_EXISTS));
    g_assert_true (super_files_editor_pane_get_modified (p));

    next_choice = SUPER_FILES_EDITOR_CHOICE_SAVE;
    super_files_editor_pane_save (p);
    wait_idle (p);
    g_assert_true (g_file_test (path, G_FILE_TEST_EXISTS));
    g_assert_false (super_files_editor_pane_get_modified (p));

    g_object_unref (pane);
    g_unlink (path);
}

static void
wait_count (SuperFilesEditorSearch *search, int expected)
{
    GtkSourceSearchContext *ctx = super_files_editor_search_get_context (search);

    for (int i = 0; i < 1000 && gtk_source_search_context_get_occurrences_count (ctx) != expected; i++) {
        g_main_context_iteration (NULL, FALSE);
        g_usleep (2000);
    }
}

static void
select_text (GtkTextBuffer *buf, const char *needle)
{
    GtkTextIter s, e, from;

    gtk_text_buffer_get_start_iter (buf, &from);
    g_assert_true (gtk_text_iter_forward_search (&from, needle, 0, &s, &e, NULL));
    gtk_text_buffer_select_range (buf, &s, &e);
}

/* find: count "n/total", next/previous with wrap, case, whole word, regex and its error */
static void
test_search (void)
{
    g_autofree char *path = NULL;
    GtkWidget *pane = open_temp ("foo Foo foobar\nfoo\n", &path);
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);
    SuperFilesEditorSearch *search = SUPER_FILES_EDITOR_SEARCH (super_files_editor_pane_get_search (p));
    GtkTextBuffer *buf = super_files_editor_pane_get_buffer (p);
    GtkTextIter s, e;

    super_files_editor_search_set_text (search, "foo");
    wait_count (search, 4);          /* foo, Foo, foobar, foo */
    g_assert_cmpstr (super_files_editor_search_get_status (search), ==, "1/4");

    super_files_editor_search_next (search);
    g_assert_cmpstr (super_files_editor_search_get_status (search), ==, "2/4");
    super_files_editor_search_previous (search);
    super_files_editor_search_previous (search);   /* wraps to the last */
    g_assert_cmpstr (super_files_editor_search_get_status (search), ==, "4/4");
    g_assert_true (gtk_text_buffer_get_selection_bounds (buf, &s, &e));
    g_assert_cmpint (gtk_text_iter_get_line (&s), ==, 1);

    gtk_source_search_settings_set_case_sensitive (super_files_editor_search_get_settings (search), TRUE);
    wait_count (search, 3);
    gtk_source_search_settings_set_at_word_boundaries (super_files_editor_search_get_settings (search), TRUE);
    wait_count (search, 2);

    gtk_source_search_settings_set_case_sensitive (super_files_editor_search_get_settings (search), FALSE);
    gtk_source_search_settings_set_at_word_boundaries (super_files_editor_search_get_settings (search), FALSE);
    gtk_source_search_settings_set_regex_enabled (super_files_editor_search_get_settings (search), TRUE);
    super_files_editor_search_set_text (search, "fo+(");   /* broken regex */
    for (int i = 0; i < 500 && gtk_source_search_context_get_regex_error (super_files_editor_search_get_context (search)) == NULL; i++) {
        g_main_context_iteration (NULL, FALSE);
        g_usleep (2000);
    }
    g_assert_cmpstr (super_files_editor_search_get_status (search), ==, "Invalid regex");

    g_object_unref (pane);
    g_unlink (path);
}

/* the current selection becomes the pattern; replace one, replace all = one undo step */
static void
test_replace (void)
{
    g_autofree char *path = NULL;
    GtkWidget *pane = open_temp ("a1 b a2 c a3\n", &path);
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);
    SuperFilesEditorSearch *search = SUPER_FILES_EDITOR_SEARCH (super_files_editor_pane_get_search (p));
    GtkTextBuffer *buf = super_files_editor_pane_get_buffer (p);
    GtkTextIter s, e;
    g_autofree char *text = NULL;

    select_text (buf, "b");
    super_files_editor_search_show (search, TRUE);
    super_files_editor_search_set_replacement (search, "XX");
    wait_count (search, 1);
    super_files_editor_search_replace_one (search);
    gtk_text_buffer_get_bounds (buf, &s, &e);
    text = gtk_text_buffer_get_text (buf, &s, &e, FALSE);
    g_assert_cmpstr (text, ==, "a1 XX a2 c a3\n");

    super_files_editor_search_set_text (search, "a");
    wait_count (search, 3);
    super_files_editor_search_set_replacement (search, "Z");
    super_files_editor_search_replace_all (search);
    g_free (text);
    gtk_text_buffer_get_bounds (buf, &s, &e);
    text = gtk_text_buffer_get_text (buf, &s, &e, FALSE);
    g_assert_cmpstr (text, ==, "Z1 XX Z2 c Z3\n");

    gtk_source_buffer_undo (GTK_SOURCE_BUFFER (buf));        /* one undo reverts all three */
    g_free (text);
    gtk_text_buffer_get_bounds (buf, &s, &e);
    text = gtk_text_buffer_get_text (buf, &s, &e, FALSE);
    g_assert_cmpstr (text, ==, "a1 XX a2 c a3\n");

    g_object_unref (pane);
    g_unlink (path);
}

/* regex that matches (positive case), and "Replaced N" after Replace All */
static void
test_regex_and_replace_message (void)
{
    g_autofree char *path = NULL;
    GtkWidget *pane = open_temp ("foo Foo foobar\nfoo\n", &path);
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);
    SuperFilesEditorSearch *search = SUPER_FILES_EDITOR_SEARCH (super_files_editor_pane_get_search (p));
    GtkSourceSearchSettings *settings = super_files_editor_search_get_settings (search);

    gtk_source_search_settings_set_regex_enabled (settings, TRUE);
    super_files_editor_search_set_text (search, "\\bfoo\\b");
    wait_count (search, 3);                 /* foo, Foo, foo (not foobar) */
    g_assert_null (gtk_source_search_context_get_regex_error (super_files_editor_search_get_context (search)));
    g_assert_cmpstr (super_files_editor_search_get_status (search), ==, "1/3");

    super_files_editor_search_set_text (search, "fo+");
    wait_count (search, 4);
    super_files_editor_search_set_replacement (search, "x");
    super_files_editor_search_replace_all (search);
    g_assert_cmpstr (super_files_editor_search_get_status (search), ==, "Replaced 4 matches");

    g_object_unref (pane);
    g_unlink (path);
}

/* Deliver a key press to a widget directly (XTEST needs a focused X window, which Xvfb has none of) */
static gboolean
send_key (GtkWidget *widget, guint keyval)
{
    GdkEvent *event = gdk_event_new (GDK_KEY_PRESS);
    GdkSeat *seat = gdk_display_get_default_seat (gdk_display_get_default ());
    gboolean handled;

    event->key.window = g_object_ref (gtk_widget_get_window (widget));
    event->key.send_event = TRUE;
    event->key.time = GDK_CURRENT_TIME;
    event->key.state = 0;
    event->key.keyval = keyval;
    gdk_event_set_device (event, gdk_seat_get_keyboard (seat));
    handled = gtk_widget_event (widget, event);
    gdk_event_free (event);
    return handled;
}

/* GTK_THEME=Adwaita:dark: the editor must follow the dark scheme (dark background, light text),
 * whatever the theme CSS says. Skipped when the test is not run with a dark GTK_THEME. */
static void
test_dark_scheme (void)
{
    const char *theme = g_getenv ("GTK_THEME");
    g_autofree char *path = NULL;
    GtkWidget *window, *pane;
    GtkSourceBuffer *buffer;
    GtkSourceStyleScheme *scheme;
    GtkWidget *view = NULL;
    GtkStyleContext *ctx;
    GdkRGBA bg, fg;

    if (theme == NULL || strstr (theme, "dark") == NULL) {
        g_test_skip ("needs GTK_THEME=Adwaita:dark");
        return;
    }
    window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
    pane = open_temp ("int main(void) { return 0; }\n", &path);
    gtk_container_add (GTK_CONTAINER (window), pane);
    gtk_widget_show (pane);
    gtk_window_present (GTK_WINDOW (window));
    for (int i = 0; i < 200; i++) {
        spin ();
        g_usleep (2000);
    }
    buffer = GTK_SOURCE_BUFFER (super_files_editor_pane_get_buffer (SUPER_FILES_EDITOR_PANE (pane)));
    scheme = gtk_source_buffer_get_style_scheme (buffer);
    g_assert_nonnull (scheme);
    g_assert_cmpstr (gtk_source_style_scheme_get_id (scheme), ==, "cobalt");

    super_files_editor_pane_focus_editor (SUPER_FILES_EDITOR_PANE (pane));
    view = gtk_window_get_focus (GTK_WINDOW (window));
    g_assert_true (GTK_SOURCE_IS_VIEW (view));
    ctx = gtk_widget_get_style_context (view);
    gtk_style_context_get_background_color (ctx, GTK_STATE_FLAG_NORMAL, &bg);
    gtk_style_context_get_color (ctx, GTK_STATE_FLAG_NORMAL, &fg);
    /* dark navy background, light text: contrast must be high and the background dark */
    g_assert_cmpfloat (0.299 * bg.red + 0.587 * bg.green + 0.114 * bg.blue, <, 0.25);
    g_assert_cmpfloat (0.299 * fg.red + 0.587 * fg.green + 0.114 * fg.blue, >, 0.6);

    gtk_widget_destroy (window);
    g_object_unref (pane);
    g_unlink (path);
}

static GtkWidget *
focus_of (GtkWidget *window)
{
    return gtk_window_get_focus (GTK_WINDOW (window));
}

/* Ctrl+H focuses Replace, Tab order Find -> Replace, Esc closes the bar and gives focus back */
static void
test_search_keys (void)
{
    g_autofree char *path = NULL;
    GtkWidget *window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
    GtkWidget *pane = open_temp ("one two\n", &path);
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);
    SuperFilesEditorSearch *search = SUPER_FILES_EDITOR_SEARCH (super_files_editor_pane_get_search (p));

    gtk_container_add (GTK_CONTAINER (window), pane);
    gtk_widget_show (pane);
    gtk_window_present (GTK_WINDOW (window));
    for (int i = 0; i < 200 && !gtk_widget_get_mapped (focus_of (window) ? focus_of (window) : pane); i++) {
        spin ();
        g_usleep (2000);
    }

    super_files_editor_search_show (search, TRUE);
    spin ();
    g_assert_true (GTK_IS_ENTRY (focus_of (window)));
    g_assert_cmpstr (gtk_entry_get_placeholder_text (GTK_ENTRY (focus_of (window))), ==, "Replace with");

    g_assert_true (send_key (focus_of (window), GDK_KEY_Escape));
    spin ();
    g_assert_false (gtk_widget_get_visible (GTK_WIDGET (search)));
    g_assert_true (GTK_SOURCE_IS_VIEW (focus_of (window)));

    /* Esc with the focus in the editor while the bar is open also closes it */
    super_files_editor_search_show (search, FALSE);
    spin ();
    super_files_editor_pane_focus_editor (p);
    g_assert_true (send_key (focus_of (window), GDK_KEY_Escape));
    spin ();
    g_assert_false (gtk_widget_get_visible (GTK_WIDGET (search)));

    gtk_widget_destroy (window);
    g_object_unref (pane);
    g_unlink (path);
}

/* read-only documents cannot be replaced into */
static void
test_replace_read_only (void)
{
    g_autofree char *path = NULL;
    GtkWidget *pane = open_temp ("a b\n", &path);
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);
    SuperFilesEditorSearch *search = SUPER_FILES_EDITOR_SEARCH (super_files_editor_pane_get_search (p));
    GtkTextBuffer *buf = super_files_editor_pane_get_buffer (p);
    GtkTextIter s, e;
    g_autofree char *text = NULL;

    super_files_editor_search_set_read_only (search, TRUE);
    super_files_editor_search_set_text (search, "a");
    super_files_editor_search_set_replacement (search, "Q");
    super_files_editor_search_replace_all (search);
    gtk_text_buffer_get_bounds (buf, &s, &e);
    text = gtk_text_buffer_get_text (buf, &s, &e, FALSE);
    g_assert_cmpstr (text, ==, "a b\n");

    g_object_unref (pane);
    g_unlink (path);
}

static GFile *
temp_file (const char *dir, const char *name, const char *content)
{
    g_autofree char *path = g_build_filename (dir, name, NULL);

    g_file_set_contents (path, content, -1, NULL);
    return g_file_new_for_path (path);
}

static void
wait_tab_loaded (SuperFilesEditorPane *p, int n)
{
    GtkTextBuffer *buf = super_files_editor_pane_get_tab_buffer (p, n);

    for (int i = 0; i < 1500 && gtk_text_buffer_get_char_count (buf) == 0; i++) {
        g_main_context_iteration (NULL, FALSE);
        g_usleep (2000);
    }
}

static char *tmpdir_make (void) { return g_dir_make_tmp ("sftabsXXXXXX", NULL); }

/* two files = two tabs; opening an open file selects its tab; tab titles; same name gets the folder */
static void
test_tabs (void)
{
    g_autofree char *dir = tmpdir_make ();
    g_autofree char *sub = g_build_filename (dir, "sub", NULL);
    g_autoptr(GFile) a = NULL;
    g_autoptr(GFile) b = NULL;
    g_autoptr(GFile) a2 = NULL;
    GtkWidget *pane = g_object_ref_sink (super_files_editor_pane_new ());
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);

    g_mkdir (sub, 0700);
    a = temp_file (dir, "a.txt", "aaa\n");
    b = temp_file (dir, "b.txt", "bbb\n");
    a2 = temp_file (sub, "a.txt", "other a\n");

    super_files_editor_pane_open (p, a);
    wait_tab_loaded (p, 0);
    super_files_editor_pane_open (p, b);
    wait_tab_loaded (p, 1);
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (p), ==, 2);
    g_assert_cmpint (super_files_editor_pane_get_current_tab (p), ==, 1);

    super_files_editor_pane_open (p, a);          /* already open: jump, no new tab */
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (p), ==, 2);
    g_assert_cmpint (super_files_editor_pane_get_current_tab (p), ==, 0);
    g_assert_true (g_file_equal (super_files_editor_pane_get_location (p), a));

    gtk_text_buffer_insert_at_cursor (super_files_editor_pane_get_tab_buffer (p, 1), "x", -1);
    g_assert_cmpstr (super_files_editor_pane_get_tab_title (p, 0), ==, "a.txt");
    g_assert_cmpstr (super_files_editor_pane_get_tab_title (p, 1), ==, "* b.txt");   /* unsaved star */

    super_files_editor_pane_open (p, a2);         /* same name, other folder: parent added */
    wait_tab_loaded (p, 2);
    g_assert_true (g_str_has_prefix (super_files_editor_pane_get_tab_title (p, 0), "a.txt ("));
    g_assert_cmpstr (super_files_editor_pane_get_tab_title (p, 2), ==, "a.txt (sub)");

    super_files_editor_pane_next_tab (p, TRUE);   /* 2 -> wraps around to 0 */
    g_assert_cmpint (super_files_editor_pane_get_current_tab (p), ==, 0);
    super_files_editor_pane_next_tab (p, FALSE);  /* 0 -> wraps back to 2 */
    g_assert_cmpint (super_files_editor_pane_get_current_tab (p), ==, 2);
    super_files_editor_pane_next_tab (p, FALSE);
    g_assert_cmpint (super_files_editor_pane_get_current_tab (p), ==, 1);

    g_object_unref (pane);
}

/* closing a dirty tab asks first; Cancel keeps it; last tab closed asks the window to hide */
static void
test_close_tab_asks (void)
{
    g_autofree char *dir = tmpdir_make ();
    g_autoptr(GFile) a = temp_file (dir, "a.txt", "aaa\n");
    g_autoptr(GFile) b = temp_file (dir, "b.txt", "bbb\n");
    GtkWidget *pane = g_object_ref_sink (super_files_editor_pane_new ());
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);

    super_files_editor_pane_set_prompt_func (p, fake_prompt, NULL);
    super_files_editor_pane_open (p, a);
    wait_tab_loaded (p, 0);
    super_files_editor_pane_open (p, b);
    wait_tab_loaded (p, 1);

    gtk_text_buffer_insert_at_cursor (super_files_editor_pane_get_tab_buffer (p, 1), "x", -1);
    prompts = 0;
    next_choice = SUPER_FILES_EDITOR_CHOICE_CANCEL;
    g_assert_false (super_files_editor_pane_close_tab (p, 1));
    g_assert_cmpint (prompts, ==, 1);
    g_assert_cmpint (last_kind, ==, SUPER_FILES_EDITOR_PROMPT_CLOSE);
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (p), ==, 2);

    g_assert_true (super_files_editor_pane_close_tab (p, 0));   /* clean tab: no question */
    g_assert_cmpint (prompts, ==, 1);
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (p), ==, 1);

    next_choice = SUPER_FILES_EDITOR_CHOICE_DISCARD;
    g_assert_true (super_files_editor_pane_close_tab (p, 0));
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (p), ==, 0);

    g_object_unref (pane);
}

static char *last_names;

static SuperFilesEditorChoice
list_prompt (SuperFilesEditorPane *pane, SuperFilesEditorPrompt kind, const char *name, gpointer data)
{
    prompts++;
    last_kind = kind;
    g_free (last_names);
    last_names = g_strdup (name);
    return next_choice;
}

/* closing the window: ONE question listing every unsaved tab */
static void
test_close_all_lists (void)
{
    g_autofree char *dir = tmpdir_make ();
    g_autoptr(GFile) a = temp_file (dir, "a.txt", "aaa\n");
    g_autoptr(GFile) b = temp_file (dir, "b.txt", "bbb\n");
    g_autoptr(GFile) c = temp_file (dir, "c.txt", "ccc\n");
    GtkWidget *pane = g_object_ref_sink (super_files_editor_pane_new ());
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);
    g_autofree char *contents = NULL;
    g_autofree char *bpath = g_build_filename (dir, "b.txt", NULL);

    super_files_editor_pane_set_prompt_func (p, list_prompt, NULL);
    super_files_editor_pane_open (p, a);
    wait_tab_loaded (p, 0);
    super_files_editor_pane_open (p, b);
    wait_tab_loaded (p, 1);
    super_files_editor_pane_open (p, c);
    wait_tab_loaded (p, 2);

    prompts = 0;
    next_choice = SUPER_FILES_EDITOR_CHOICE_CANCEL;
    g_assert_true (super_files_editor_pane_confirm_close_all (p));   /* nothing dirty: no question */
    g_assert_cmpint (prompts, ==, 0);

    gtk_text_buffer_insert_at_cursor (super_files_editor_pane_get_tab_buffer (p, 0), "1", -1);
    gtk_text_buffer_insert_at_cursor (super_files_editor_pane_get_tab_buffer (p, 1), "2", -1);
    g_assert_false (super_files_editor_pane_confirm_close_all (p));  /* Cancel */
    g_assert_cmpint (prompts, ==, 1);
    g_assert_cmpint (last_kind, ==, SUPER_FILES_EDITOR_PROMPT_CLOSE_ALL);
    g_assert_cmpstr (last_names, ==, "a.txt\nb.txt");               /* both dirty tabs, clean c.txt not listed */

    next_choice = SUPER_FILES_EDITOR_CHOICE_SAVE;                    /* Save All */
    g_assert_true (super_files_editor_pane_confirm_close_all (p));
    g_assert_cmpint (prompts, ==, 2);
    g_file_get_contents (bpath, &contents, NULL, NULL);
    g_assert_nonnull (strstr (contents, "2"));

    super_files_editor_pane_close_all (p);
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (p), ==, 0);
    g_free (last_names);
    last_names = NULL;
    g_object_unref (pane);
}

/* the question names tabs the same way the tabs are named: same name in two folders is told apart */
static void
test_prompt_unique_names (void)
{
    g_autofree char *dir = tmpdir_make ();
    g_autofree char *sub = g_build_filename (dir, "sub", NULL);
    g_autoptr(GFile) a = NULL;
    g_autoptr(GFile) a2 = NULL;
    GtkWidget *pane = g_object_ref_sink (super_files_editor_pane_new ());
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);

    g_mkdir (sub, 0700);
    a = temp_file (dir, "same.txt", "1\n");
    a2 = temp_file (sub, "same.txt", "2\n");
    super_files_editor_pane_set_prompt_func (p, list_prompt, NULL);
    super_files_editor_pane_open (p, a);
    wait_tab_loaded (p, 0);
    super_files_editor_pane_open (p, a2);
    wait_tab_loaded (p, 1);
    gtk_text_buffer_insert_at_cursor (super_files_editor_pane_get_tab_buffer (p, 0), "x", -1);
    gtk_text_buffer_insert_at_cursor (super_files_editor_pane_get_tab_buffer (p, 1), "y", -1);

    prompts = 0;
    next_choice = SUPER_FILES_EDITOR_CHOICE_CANCEL;
    g_assert_false (super_files_editor_pane_confirm_close_all (p));
    g_assert_cmpint (prompts, ==, 1);
    g_assert_nonnull (strstr (last_names, "same.txt (sftabs"));
    g_assert_nonnull (strstr (last_names, "same.txt (sub)"));

    super_files_editor_pane_close_all (p);
    g_object_unref (pane);
}

static char *last_message;

static void
message_cb (SuperFilesEditorPane *pane, const char *msg, gpointer data)
{
    g_free (last_message);
    last_message = g_strdup (msg);
}

/* a refused file leaves no tab; the reason is sent as a message (status bar) */
static void
test_refused_no_tab (void)
{
    g_autofree char *dir = tmpdir_make ();
    g_autoptr(GFile) bin = temp_file (dir, "x.bin", "ab");
    g_autoptr(GFile) ok = temp_file (dir, "ok.txt", "fine\n");
    g_autofree char *binpath = g_build_filename (dir, "x.bin", NULL);
    GtkWidget *pane = g_object_ref_sink (super_files_editor_pane_new ());
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);

    g_file_set_contents (binpath, "ab\0cd\0\1\2", 8, NULL);
    g_signal_connect (p, "message", G_CALLBACK (message_cb), NULL);
    super_files_editor_pane_open (p, ok);
    wait_tab_loaded (p, 0);
    super_files_editor_pane_open (p, bin);
    for (int i = 0; i < 300 && last_message == NULL; i++) {
        g_main_context_iteration (NULL, FALSE);
        g_usleep (2000);
    }
    g_assert_nonnull (last_message);
    g_assert_nonnull (strstr (last_message, "x.bin"));
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (p), ==, 1);   /* only ok.txt */
    g_free (last_message);
    last_message = NULL;
    g_object_unref (pane);
}

/* ---- multi-cursor, on a plain GtkSourceView ---- */

static GtkSourceView *
mc_view (const char *text, SuperFilesEditorMulticursor **mc)
{
    GtkSourceView *view = GTK_SOURCE_VIEW (g_object_ref_sink (gtk_source_view_new ()));
    GtkTextBuffer *buf = gtk_text_view_get_buffer (GTK_TEXT_VIEW (view));

    gtk_text_buffer_set_text (buf, text, -1);
    gtk_text_buffer_set_modified (buf, FALSE);
    *mc = super_files_editor_multicursor_new (view);
    return view;
}

static char *
text_of (GtkSourceView *view)
{
    GtkTextBuffer *buf = gtk_text_view_get_buffer (GTK_TEXT_VIEW (view));
    GtkTextIter s, e;

    gtk_text_buffer_get_bounds (buf, &s, &e);
    return gtk_text_buffer_get_text (buf, &s, &e, FALSE);
}

static void
place (GtkSourceView *view, int line, int col)
{
    GtkTextBuffer *buf = gtk_text_view_get_buffer (GTK_TEXT_VIEW (view));
    GtkTextIter it;

    gtk_text_buffer_get_iter_at_line_offset (buf, &it, line, col);
    gtk_text_buffer_place_cursor (buf, &it);
}

static void
add_at (SuperFilesEditorMulticursor *mc, GtkSourceView *view, int line, int col)
{
    GtkTextIter it;

    gtk_text_buffer_get_iter_at_line_offset (gtk_text_view_get_buffer (GTK_TEXT_VIEW (view)), &it, line, col);
    super_files_editor_multicursor_add_at (mc, &it);
}

static gboolean
key (SuperFilesEditorMulticursor *mc, guint keyval, guint state)
{
    GdkEvent *ev = gdk_event_new (GDK_KEY_PRESS);
    gboolean r;

    ev->key.keyval = keyval;
    ev->key.state = state;
    r = super_files_editor_multicursor_handle_key (mc, &ev->key);
    gdk_event_free (ev);
    return r;
}

/* extra carets, typing/deleting in several places, ONE undo step for each keystroke */
static void
test_mc_edit_undo (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("aaa\nbbb\nccc\n", &mc);
    GtkSourceBuffer *buf = GTK_SOURCE_BUFFER (gtk_text_view_get_buffer (GTK_TEXT_VIEW (view)));
    g_autofree char *t = NULL;

    place (view, 0, 0);
    add_at (mc, view, 1, 0);
    add_at (mc, view, 2, 0);
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 3);

    g_assert_true (key (mc, GDK_KEY_X, GDK_SHIFT_MASK));          /* typed through the key hook */
    t = text_of (view);
    g_assert_cmpstr (t, ==, "Xaaa\nXbbb\nXccc\n");
    gtk_source_buffer_undo (buf);                                  /* one undo reverts all three */
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "aaa\nbbb\nccc\n");

    /* backspace / delete on every cursor */
    place (view, 0, 0);                                            /* after an undo, start from a clean cursor set */
    super_files_editor_multicursor_clear (mc);
    add_at (mc, view, 1, 0);
    add_at (mc, view, 2, 0);
    super_files_editor_multicursor_insert_text (mc, "X");
    super_files_editor_multicursor_backspace (mc);                 /* removes the X's */
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "aaa\nbbb\nccc\n");
    super_files_editor_multicursor_delete (mc);                    /* removes the first char at each cursor */
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "aa\nbb\ncc\n");

    super_files_editor_multicursor_newline (mc);
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "\naa\n\nbb\n\ncc\n");

    g_object_unref (view);
}

/* Ctrl+D: word under the caret first, then each next occurrence; typing replaces all; one undo */
static void
test_mc_select_next (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("foo bar foo baz foo", &mc);
    GtkSourceBuffer *buf = GTK_SOURCE_BUFFER (gtk_text_view_get_buffer (GTK_TEXT_VIEW (view)));
    g_autofree char *t = NULL;

    place (view, 0, 1);                                            /* inside the first "foo" */
    g_assert_true (key (mc, GDK_KEY_d, GDK_CONTROL_MASK));
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 1);   /* only the word is selected */
    g_assert_true (key (mc, GDK_KEY_d, GDK_CONTROL_MASK));
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 2);
    g_assert_true (key (mc, GDK_KEY_d, GDK_CONTROL_MASK));
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 3);
    key (mc, GDK_KEY_d, GDK_CONTROL_MASK);                         /* no more occurrences: unchanged */
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 3);

    super_files_editor_multicursor_insert_text (mc, "Q");
    t = text_of (view);
    g_assert_cmpstr (t, ==, "Q bar Q baz Q");
    gtk_source_buffer_undo (buf);
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "foo bar foo baz foo");

    g_assert_true (key (mc, GDK_KEY_Escape, 0));                   /* Esc: back to one cursor */
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 1);
    g_assert_false (key (mc, GDK_KEY_Escape, 0));                  /* nothing to do: not consumed */

    g_object_unref (view);
}

/* two carets that meet become one; Alt+Shift+Down adds a caret below */
static void
test_mc_no_overlap_and_lines (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("abc\nde\nfghij\n", &mc);
    g_autofree char *t = NULL;

    place (view, 0, 1);
    add_at (mc, view, 0, 2);
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 2);
    super_files_editor_multicursor_backspace (mc);                 /* removes "a" and "b": both carets land at 0 */
    t = text_of (view);
    g_assert_cmpstr (t, ==, "c\nde\nfghij\n");
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 1);   /* merged */

    add_at (mc, view, 0, 0);                                       /* the primary caret is there already */
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 1);
    add_at (mc, view, 1, 1);
    add_at (mc, view, 1, 1);                                       /* clicking an existing caret removes it */
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 1);

    place (view, 1, 2);
    g_assert_true (key (mc, GDK_KEY_Down, GDK_MOD1_MASK | GDK_SHIFT_MASK));
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 2);
    g_assert_true (key (mc, GDK_KEY_Up, GDK_MOD1_MASK | GDK_SHIFT_MASK));          /* above the last added one: line 1 = the primary line */
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 2);    /* same spot as the primary: merged */

    g_object_unref (view);
}

/* arrows / Home / End on every cursor */
static void
test_mc_move (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("abc\nabc\n", &mc);
    GtkTextBuffer *buf = gtk_text_view_get_buffer (GTK_TEXT_VIEW (view));
    g_autofree char *t = NULL;

    place (view, 0, 1);
    add_at (mc, view, 1, 1);
    key (mc, GDK_KEY_Right, 0);
    super_files_editor_multicursor_insert_text (mc, "-");
    t = text_of (view);
    g_assert_cmpstr (t, ==, "ab-c\nab-c\n");
    key (mc, GDK_KEY_Home, 0);
    super_files_editor_multicursor_insert_text (mc, ">");
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, ">ab-c\n>ab-c\n");
    key (mc, GDK_KEY_End, 0);
    key (mc, GDK_KEY_Left, 0);
    super_files_editor_multicursor_insert_text (mc, "<");
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, ">ab-<c\n>ab-<c\n");
    (void) buf;

    g_object_unref (view);
}

/* Up/Down move every cursor and keep the column; Shift extends every selection */
static void
test_mc_vertical_and_shift (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("abcd\nabcd\nab\nabcd\n", &mc);
    g_autofree char *t = NULL;
    g_autofree char *sel = NULL;

    place (view, 0, 2);
    add_at (mc, view, 1, 2);
    g_assert_true (key (mc, GDK_KEY_Down, 0));
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 2);    /* not merged into one */
    super_files_editor_multicursor_insert_text (mc, "-");
    t = text_of (view);
    g_assert_cmpstr (t, ==, "abcd\nab-cd\nab-\nabcd\n");                             /* line 3 is short: caret at its end */
    key (mc, GDK_KEY_Up, 0);
    super_files_editor_multicursor_insert_text (mc, "+");
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "abc+d\nab-+cd\nab-\nabcd\n");                           /* back on lines 0 and 1, column kept */
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 2);
    key (mc, GDK_KEY_Up, 0);                                                         /* the top one cannot go up: they meet and merge */
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 1);

    /* Shift+Right grows both selections */
    g_object_unref (view);
    view = mc_view ("abcd\nabcd\n", &mc);
    place (view, 0, 1);
    add_at (mc, view, 1, 1);
    g_assert_true (key (mc, GDK_KEY_Right, GDK_SHIFT_MASK));
    g_assert_true (key (mc, GDK_KEY_Right, GDK_SHIFT_MASK));
    sel = super_files_editor_multicursor_get_selected_text (mc);
    g_assert_cmpstr (sel, ==, "bc\nbc");                                             /* copied text: one selection per line */
    super_files_editor_multicursor_insert_text (mc, "X");
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "aXd\naXd\n");
    key (mc, GDK_KEY_End, GDK_SHIFT_MASK);
    g_free (sel);
    sel = super_files_editor_multicursor_get_selected_text (mc);
    g_assert_cmpstr (sel, ==, "d\nd");

    g_object_unref (view);
}

/* pasting as many lines as there are cursors gives each cursor one line */
static void
test_mc_paste_lines (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("a\nb\nc\n", &mc);
    g_autofree char *t = NULL;

    place (view, 0, 1);
    add_at (mc, view, 1, 1);
    add_at (mc, view, 2, 1);
    super_files_editor_multicursor_paste_text (mc, "1\n2\n3\n");
    t = text_of (view);
    g_assert_cmpstr (t, ==, "a1\nb2\nc3\n");

    super_files_editor_multicursor_paste_text (mc, "x\ny");                          /* 2 lines, 3 cursors: whole text everywhere */
    g_free (t);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "a1x\ny\nb2x\ny\nc3x\ny\n");
    g_object_unref (view);
}

/* a clipboard answer arriving after the view is gone must not touch freed memory (run under ASan) */
static void
test_mc_view_gone (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("a\nb\n", &mc);

    g_object_ref (mc);                      /* what a pending clipboard request holds */
    place (view, 0, 1);
    add_at (mc, view, 1, 1);
    g_object_unref (view);                  /* tab closed */
    super_files_editor_multicursor_paste_text (mc, "zz");
    super_files_editor_multicursor_insert_text (mc, "q");
    super_files_editor_multicursor_move (mc, SUPER_FILES_MC_MOVE_RIGHT, FALSE);
    super_files_editor_multicursor_clear (mc);
    g_object_unref (mc);
}

/* Ctrl+click adds a cursor where you click, a plain click goes back to one cursor */
static void
test_mc_ctrl_click (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("abcdef\nabcdef\nabcdef\n", &mc);
    GtkWidget *window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
    GtkTextBuffer *buf = gtk_text_view_get_buffer (GTK_TEXT_VIEW (view));
    GtkTextIter it;
    GdkRectangle r;
    int wx, wy;
    GdkEvent *ev;

    gtk_container_add (GTK_CONTAINER (window), GTK_WIDGET (view));
    place (view, 0, 0);
    gtk_widget_show_all (window);
    for (int i = 0; i < 100; i++) {
        spin ();
        g_usleep (2000);
    }
    gtk_text_buffer_get_iter_at_line_offset (buf, &it, 1, 3);
    gtk_text_view_get_iter_location (GTK_TEXT_VIEW (view), &it, &r);
    gtk_text_view_buffer_to_window_coords (GTK_TEXT_VIEW (view), GTK_TEXT_WINDOW_TEXT, r.x, r.y + r.height / 2, &wx, &wy);

    ev = gdk_event_new (GDK_BUTTON_PRESS);
    ev->button.button = 1;
    ev->button.x = wx;
    ev->button.y = wy;
    ev->button.state = GDK_CONTROL_MASK;
    g_assert_true (super_files_editor_multicursor_handle_button (mc, &ev->button));
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 2);
    super_files_editor_multicursor_insert_text (mc, "!");
    {
        GtkTextIter s, e;
        g_autofree char *t = NULL;

        gtk_text_buffer_get_bounds (buf, &s, &e);
        t = gtk_text_buffer_get_text (buf, &s, &e, FALSE);
        g_assert_nonnull (strstr (t, "abc!def"));                                    /* clicked spot */
        g_assert_nonnull (strstr (t, "!abcdef"));                                    /* primary caret was at the start */
    }
    ev->button.state = 0;                                                            /* plain click: one cursor again */
    g_assert_false (super_files_editor_multicursor_handle_button (mc, &ev->button));
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 1);
    gdk_event_free (ev);

    gtk_widget_destroy (window);
    g_object_unref (view);
}

/* a read-only view cannot be edited, but cursors can still be added */
static void
test_mc_read_only (void)
{
    SuperFilesEditorMulticursor *mc;
    GtkSourceView *view = mc_view ("aaa\nbbb\n", &mc);
    g_autofree char *t = NULL;

    gtk_text_view_set_editable (GTK_TEXT_VIEW (view), FALSE);
    place (view, 0, 0);
    add_at (mc, view, 1, 0);
    g_assert_cmpuint (super_files_editor_multicursor_get_n_cursors (mc), ==, 2);
    super_files_editor_multicursor_insert_text (mc, "X");
    super_files_editor_multicursor_backspace (mc);
    super_files_editor_multicursor_delete (mc);
    t = text_of (view);
    g_assert_cmpstr (t, ==, "aaa\nbbb\n");

    g_object_unref (view);
}

/* minimap switch keeps its state across tabs and reports the change */
static int minimap_events;

static void
minimap_cb (SuperFilesEditorPane *pane, gboolean show, gpointer data)
{
    minimap_events++;
}

static void
test_minimap (void)
{
    g_autofree char *dir = tmpdir_make ();
    g_autoptr(GFile) a = temp_file (dir, "a.txt", "aaa\n");
    g_autoptr(GFile) b = temp_file (dir, "b.txt", "bbb\n");
    GtkWidget *pane = g_object_ref_sink (super_files_editor_pane_new ());
    SuperFilesEditorPane *p = SUPER_FILES_EDITOR_PANE (pane);

    g_signal_connect (p, "minimap-changed", G_CALLBACK (minimap_cb), NULL);
    minimap_events = 0;
    g_assert_false (super_files_editor_pane_get_minimap (p));
    super_files_editor_pane_open (p, a);
    wait_tab_loaded (p, 0);
    super_files_editor_pane_set_minimap (p, TRUE);
    super_files_editor_pane_set_minimap (p, TRUE);          /* no change, no event */
    g_assert_cmpint (minimap_events, ==, 1);
    super_files_editor_pane_open (p, b);                    /* a new tab keeps it on */
    wait_tab_loaded (p, 1);
    g_assert_true (super_files_editor_pane_get_minimap (p));
    super_files_editor_pane_set_minimap (p, FALSE);
    g_assert_cmpint (minimap_events, ==, 2);
    g_assert_nonnull (super_files_editor_pane_get_multicursor (p));

    g_object_unref (pane);
}

static void
test_refuse_latin1 (void)
{
    g_autofree char *path = NULL;
    GtkWidget *pane = g_object_ref_sink (super_files_editor_pane_new ());
    g_autoptr(GFile) file = NULL;
    int fd = g_file_open_tmp ("sfeditorXXXXXX.txt", &path, NULL);

    close (fd);
    g_file_set_contents (path, "caf\xe9 cr\xe8me br\xfbl\xe9" "e et du texte latin\n", -1, NULL);
    file = g_file_new_for_path (path);
    super_files_editor_pane_open (SUPER_FILES_EDITOR_PANE (pane), file);
    for (int i = 0; i < 100; i++) {
        spin ();
        g_usleep (2000);
    }
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (SUPER_FILES_EDITOR_PANE (pane)), ==, 0);
    g_object_unref (pane);
    g_unlink (path);
}

static void
test_refuse_binary (void)
{
    g_autofree char *path = NULL;
    g_autoptr(GFile) file = NULL;
    GtkWidget *pane = super_files_editor_pane_new ();
    int fd = g_file_open_tmp ("sfeditorXXXXXX.bin", &path, NULL);

    close (fd);
    g_file_set_contents (path, "ab\0cd\0\1\2\3", 9, NULL);
    file = g_file_new_for_path (path);
    g_object_ref_sink (pane);

    super_files_editor_pane_open (SUPER_FILES_EDITOR_PANE (pane), file);
    for (int i = 0; i < 100; i++) {
        spin ();
        g_usleep (2000);
    }
    g_assert_cmpint (super_files_editor_pane_get_n_tabs (SUPER_FILES_EDITOR_PANE (pane)), ==, 0);   /* no dead tab */
    g_assert_null (super_files_editor_pane_get_location (SUPER_FILES_EDITOR_PANE (pane)));

    g_object_unref (pane);
    g_unlink (path);
}

int
main (int argc, char **argv)
{
    if (!gtk_init_check (&argc, &argv)) {
        g_print ("1..0 # SKIP no display\n");
        return 77;
    }
    g_test_init (&argc, &argv, NULL);
    g_test_add_func ("/editor-pane/load-edit-save", test_load_edit_save);
    g_test_add_func ("/editor-pane/refuse-binary", test_refuse_binary);
    g_test_add_func ("/editor-pane/refuse-latin1", test_refuse_latin1);
    g_test_add_func ("/editor-pane/mc-edit-undo", test_mc_edit_undo);
    g_test_add_func ("/editor-pane/mc-select-next", test_mc_select_next);
    g_test_add_func ("/editor-pane/mc-no-overlap-and-lines", test_mc_no_overlap_and_lines);
    g_test_add_func ("/editor-pane/mc-move", test_mc_move);
    g_test_add_func ("/editor-pane/mc-read-only", test_mc_read_only);
    g_test_add_func ("/editor-pane/mc-vertical-shift", test_mc_vertical_and_shift);
    g_test_add_func ("/editor-pane/mc-paste-lines", test_mc_paste_lines);
    g_test_add_func ("/editor-pane/mc-view-gone", test_mc_view_gone);
    g_test_add_func ("/editor-pane/mc-ctrl-click", test_mc_ctrl_click);
    g_test_add_func ("/editor-pane/minimap", test_minimap);
    g_test_add_func ("/editor-pane/tabs", test_tabs);
    g_test_add_func ("/editor-pane/close-tab-asks", test_close_tab_asks);
    g_test_add_func ("/editor-pane/close-all-lists", test_close_all_lists);
    g_test_add_func ("/editor-pane/prompt-unique-names", test_prompt_unique_names);
    g_test_add_func ("/editor-pane/refused-no-tab", test_refused_no_tab);
    g_test_add_func ("/editor-pane/modified-during-save", test_modified_during_save);
    g_test_add_func ("/editor-pane/close-asks", test_close_asks);
    g_test_add_func ("/editor-pane/save-conflict", test_save_conflict);
    g_test_add_func ("/editor-pane/save-deleted", test_save_deleted);
    g_test_add_func ("/editor-pane/search", test_search);
    g_test_add_func ("/editor-pane/replace", test_replace);
    g_test_add_func ("/editor-pane/replace-read-only", test_replace_read_only);
    g_test_add_func ("/editor-pane/regex-and-replace-message", test_regex_and_replace_message);
    g_test_add_func ("/editor-pane/search-keys", test_search_keys);
    g_test_add_func ("/editor-pane/dark-scheme", test_dark_scheme);
    return g_test_run ();
}
