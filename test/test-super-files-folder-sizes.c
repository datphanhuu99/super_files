/* Regression coverage for the size formatter, comparator and async counts. */
#include <gtk/gtk.h>
#include <glib/gstdio.h>
#include <string.h>
#include <libsuper-files-private/super-files-directory.h>
#include <libsuper-files-private/super-files-file-private.h>
#include <libsuper-files-private/super-files-global-preferences.h>

static SuperFilesFile *
make_file (const char *uri, GFileType type)
{
    SuperFilesFile *file = super_files_file_get_by_uri (uri);

    file->details->type = type;
    file->details->got_file_info = TRUE;
    file->details->got_directory_count = TRUE;
    file->details->directory_count_is_up_to_date = TRUE;
    return file;
}

static void
test_size_labels_and_sorting (void)
{
    SuperFilesFile *small, *large, *regular;
    char *label, *expected;

    small = make_file ("file:///tmp/super-files-size-test-small", G_FILE_TYPE_DIRECTORY);
    large = make_file ("file:///tmp/super-files-size-test-large", G_FILE_TYPE_DIRECTORY);
    regular = make_file ("file:///tmp/super-files-size-test-file", G_FILE_TYPE_REGULAR);
    small->details->directory_count = 10;
    large->details->directory_count = 1;
    small->details->deep_size = 100;
    large->details->deep_size = 100000;
    regular->details->size = 1000;
    small->details->deep_counts_status = SUPER_FILES_REQUEST_DONE;
    large->details->deep_counts_status = SUPER_FILES_REQUEST_DONE;

    g_settings_set_boolean (super_files_preferences, SUPER_FILES_PREFERENCES_SHOW_FOLDER_SIZES, TRUE);
    label = super_files_file_get_string_attribute (large, "size");
    expected = g_format_size_full (100000, super_files_global_preferences_get_size_prefix_preference ());
    g_assert_cmpstr (label, ==, expected);
    g_free (label);
    g_free (expected);
    g_assert_cmpint (super_files_file_compare_for_sort (large, small, SUPER_FILES_FILE_SORT_BY_SIZE,
                                                       FALSE, FALSE, TRUE, NULL), <, 0);
    g_assert_cmpint (super_files_file_compare_for_sort (large, regular, SUPER_FILES_FILE_SORT_BY_SIZE,
                                                       FALSE, FALSE, FALSE, NULL), >, 0);
    /* The folder-first preference still wins over a smaller byte total. */
    g_assert_cmpint (super_files_file_compare_for_sort (small, regular, SUPER_FILES_FILE_SORT_BY_SIZE,
                                                       TRUE, FALSE, FALSE, NULL), <, 0);

    large->details->deep_counts_status = SUPER_FILES_REQUEST_IN_PROGRESS;
    label = super_files_file_get_string_attribute (large, "size");
    g_assert_cmpstr (label, ==, "…");
    g_free (label);
    large->details->deep_counts_status = SUPER_FILES_REQUEST_DONE;
    large->details->deep_size = 0;
    label = super_files_file_get_string_attribute (large, "size");
    expected = g_format_size_full (0, super_files_global_preferences_get_size_prefix_preference ());
    g_assert_cmpstr (label, ==, expected);
    g_free (label);
    g_free (expected);

    g_settings_set_boolean (super_files_preferences, SUPER_FILES_PREFERENCES_SHOW_FOLDER_SIZES, FALSE);
    label = super_files_file_get_string_attribute (large, "size");
    g_assert_nonnull (strstr (label, "1"));
    g_free (label);
    g_assert_cmpint (super_files_file_compare_for_sort (large, small, SUPER_FILES_FILE_SORT_BY_SIZE,
                                                       FALSE, FALSE, FALSE, NULL), <, 0);
    super_files_file_unref (small);
    super_files_file_unref (large);
    super_files_file_unref (regular);
}

static void
test_async_count_and_cancellation (void)
{
    char *root, *nested, *payload, *uri;
    SuperFilesFile *folder;
    gint64 deadline;
    goffset size = 0;
    guint files = 0;
    int client, other_client;

    root = g_dir_make_tmp ("super-files-deep-count-XXXXXX", NULL);
    g_assert_nonnull (root);
    nested = g_build_filename (root, "nested", NULL);
    g_assert_cmpint (g_mkdir (nested, 0700), ==, 0);
    payload = g_build_filename (nested, "payload", NULL);
    g_assert_true (g_file_set_contents (payload, "recursive payload", -1, NULL));
    uri = g_filename_to_uri (root, NULL, NULL);
    folder = make_file (uri, G_FILE_TYPE_DIRECTORY);

    /* A file-specific subscription has the same async engine as a view's
     * directory subscription. Independent owners must not cancel each other. */
    super_files_file_monitor_add (folder, &client, SUPER_FILES_FILE_ATTRIBUTE_DEEP_COUNTS);
    super_files_file_monitor_add (folder, &other_client, SUPER_FILES_FILE_ATTRIBUTE_DEEP_COUNTS);
    super_files_file_monitor_remove (folder, &client);
    deadline = g_get_monotonic_time () + 10 * G_TIME_SPAN_SECOND;
    while (super_files_file_get_deep_counts (folder, NULL, &files, NULL, NULL, &size, TRUE)
           != SUPER_FILES_REQUEST_DONE && g_get_monotonic_time () < deadline) {
        g_main_context_iteration (NULL, FALSE);
        g_usleep (1000);
    }
    g_assert_cmpint (folder->details->deep_counts_status, ==, SUPER_FILES_REQUEST_DONE);
    g_assert_cmpuint (files, ==, 1);
    g_assert_cmpint (size, >=, strlen ("recursive payload"));
    super_files_file_monitor_remove (folder, &other_client);

    /* Completed results need refreshing when a view enables the mode again. */
    {
        char contents[32768] = { 0 };
        goffset old_size = size;

        g_assert_true (g_file_set_contents (payload, contents, sizeof contents, NULL));
        super_files_file_recompute_deep_counts (folder);
        super_files_file_monitor_add (folder, &client, SUPER_FILES_FILE_ATTRIBUTE_DEEP_COUNTS);
        deadline = g_get_monotonic_time () + 10 * G_TIME_SPAN_SECOND;
        while (super_files_file_get_deep_counts (folder, NULL, NULL, NULL, NULL, &size, TRUE)
               != SUPER_FILES_REQUEST_DONE && g_get_monotonic_time () < deadline) {
            g_main_context_iteration (NULL, FALSE);
            g_usleep (1000);
        }
        g_assert_cmpint (folder->details->deep_counts_status, ==, SUPER_FILES_REQUEST_DONE);
        g_assert_cmpint (size, >, old_size);
        super_files_file_monitor_remove (folder, &client);
    }

    /* Removing the final subscription resets a running count. */
    super_files_file_recompute_deep_counts (folder);
    super_files_file_monitor_add (folder, &client, SUPER_FILES_FILE_ATTRIBUTE_DEEP_COUNTS);
    g_assert_cmpint (folder->details->deep_counts_status, ==, SUPER_FILES_REQUEST_IN_PROGRESS);
    super_files_file_monitor_remove (folder, &client);
    g_assert_cmpint (folder->details->deep_counts_status, ==, SUPER_FILES_REQUEST_NOT_STARTED);

    /* Drain cancelled async callbacks before deleting their locations. */
    deadline = g_get_monotonic_time () + 100 * G_TIME_SPAN_MILLISECOND;
    while (g_get_monotonic_time () < deadline) {
        g_main_context_iteration (NULL, FALSE);
        g_usleep (1000);
    }
    super_files_file_unref (folder);
    g_unlink (payload);
    g_rmdir (nested);
    g_rmdir (root);
    g_free (uri);
    g_free (payload);
    g_free (nested);
    g_free (root);
}

int
main (int argc, char **argv)
{
    g_test_init (&argc, &argv, NULL);
    if (!gtk_init_check (&argc, &argv)) {
        return 77;
    }
    g_setenv ("GSETTINGS_BACKEND", "memory", TRUE);
    super_files_preferences = g_settings_new ("org.superfiles.preferences");
    super_files_icon_view_preferences = g_settings_new ("org.superfiles.icon-view");
    g_settings_set_enum (super_files_preferences, SUPER_FILES_PREFERENCES_SHOW_DIRECTORY_ITEM_COUNTS, 0);
    g_test_add_func ("/folder-sizes/labels-and-sorting", test_size_labels_and_sorting);
    g_test_add_func ("/folder-sizes/async-and-cancellation", test_async_count_and_cancellation);
    return g_test_run ();
}
