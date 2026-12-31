/* Tests for SuperFilesEditorPane: load, modify marker, save, refuse binary/large.
 * Needs a display (run under xvfb-run); skipped otherwise. */
#include <config.h>
#include <gtk/gtk.h>
#include <glib/gstdio.h>
#include <string.h>
#include <unistd.h>
#include "super-files-editor-pane.h"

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
    g_assert_cmpint (gtk_text_buffer_get_char_count (super_files_editor_pane_get_buffer (SUPER_FILES_EDITOR_PANE (pane))), ==, 0);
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
    return g_test_run ();
}
