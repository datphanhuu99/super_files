/* super-files-compress.c - Nautilus-style Compress and Extract Here.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the Free
 * Software Foundation; either version 2 of the License, or (at your option)
 * any later version.
 */

#include <config.h>

#include "super-files-compress.h"

#include <string.h>
#include <glib/gi18n.h>

#define STDERR_MAX_CHARS 2000

static const char *archive_extensions[] = {
    ".tar.gz", ".tar.bz2", ".tar.xz", ".tar.zst", ".tar.lz", ".tar.lzma", ".tar.Z",
    ".tgz", ".tbz", ".tbz2", ".txz", ".tzst",
    ".tar", ".zip", ".7z", ".rar", NULL
};

static const char *
find_archive_extension (const char *basename)
{
    gsize len;
    int i;

    if (basename == NULL) {
        return NULL;
    }

    len = strlen (basename);

    for (i = 0; archive_extensions[i] != NULL; i++) {
        gsize ext_len = strlen (archive_extensions[i]);

        if (len > ext_len &&
            g_ascii_strcasecmp (basename + len - ext_len, archive_extensions[i]) == 0) {
            return archive_extensions[i];
        }
    }

    return NULL;
}

gboolean
super_files_compress_is_archive_name (const char *basename)
{
    return find_archive_extension (basename) != NULL;
}

char *
super_files_compress_strip_archive_extension (const char *basename)
{
    const char *ext = find_archive_extension (basename);

    if (ext == NULL) {
        return g_strdup (basename);
    }

    return g_strndup (basename, strlen (basename) - strlen (ext));
}

char *
super_files_compress_unique_name (GFile      *dir,
                                  const char *base,
                                  const char *suffix)
{
    int n;

    for (n = 1; n < 10000; n++) {
        char *name;
        GFile *child;
        gboolean exists;

        if (n == 1) {
            name = g_strconcat (base, suffix, NULL);
        } else {
            name = g_strdup_printf ("%s (%d)%s", base, n, suffix);
        }

        child = g_file_get_child (dir, name);
        exists = g_file_query_exists (child, NULL);
        g_object_unref (child);

        if (!exists) {
            return name;
        }

        g_free (name);
    }

    return g_strconcat (base, suffix, NULL);
}

static char *
find_7z (void)
{
    static const char *names[] = { "7z", "7zz", "7za", NULL };
    int i;

    for (i = 0; names[i] != NULL; i++) {
        char *path = g_find_program_in_path (names[i]);

        if (path != NULL) {
            return path;
        }
    }

    return NULL;
}

static char *
require_program (const char  *name,
                 GError     **error)
{
    char *path;

    if (g_strcmp0 (name, "7z") == 0) {
        path = find_7z ();
    } else {
        path = g_find_program_in_path (name);
    }

    if (path == NULL) {
        g_set_error (error, G_IO_ERROR, G_IO_ERROR_NOT_FOUND,
                     _("The program “%s” is not installed."),
                     g_strcmp0 (name, "7z") == 0 ? "7z (p7zip-full / 7zip)" : name);
    }

    return path;
}

GStrv
super_files_compress_build_argv (SuperFilesCompressFormat   format,
                                 const char                *archive_name,
                                 const char * const        *items,
                                 const char                *password,
                                 GError                   **error)
{
    GPtrArray *argv;
    char *program;
    int i;

    switch (format) {
    case SUPER_FILES_COMPRESS_ZIP:
        program = require_program ("zip", error);
        break;
    case SUPER_FILES_COMPRESS_TAR_XZ:
        program = require_program ("tar", error);
        break;
    case SUPER_FILES_COMPRESS_ZIP_ENCRYPTED:
    case SUPER_FILES_COMPRESS_7Z:
    default:
        program = require_program ("7z", error);
        break;
    }

    if (program == NULL) {
        return NULL;
    }

    argv = g_ptr_array_new ();
    g_ptr_array_add (argv, program);

    switch (format) {
    case SUPER_FILES_COMPRESS_ZIP:
        /* Info-ZIP has no "--"; items get a "./" prefix below instead. */
        g_ptr_array_add (argv, g_strdup ("-r"));
        g_ptr_array_add (argv, g_strdup ("-q"));
        g_ptr_array_add (argv, g_strdup ("-y"));
        g_ptr_array_add (argv, g_strconcat ("./", archive_name, NULL));
        break;
    case SUPER_FILES_COMPRESS_TAR_XZ:
        g_ptr_array_add (argv, g_strdup ("-cJf"));
        g_ptr_array_add (argv, g_strconcat ("./", archive_name, NULL));
        g_ptr_array_add (argv, g_strdup ("--"));
        break;
    case SUPER_FILES_COMPRESS_ZIP_ENCRYPTED:
        g_ptr_array_add (argv, g_strdup ("a"));
        g_ptr_array_add (argv, g_strdup ("-tzip"));
        g_ptr_array_add (argv, g_strconcat ("-p", password != NULL ? password : "", NULL));
        g_ptr_array_add (argv, g_strdup ("-bd"));
        g_ptr_array_add (argv, g_strdup ("-bso0"));
        g_ptr_array_add (argv, g_strdup ("-bsp0"));
        g_ptr_array_add (argv, g_strdup ("--"));
        g_ptr_array_add (argv, g_strdup (archive_name));
        break;
    case SUPER_FILES_COMPRESS_7Z:
    default:
        g_ptr_array_add (argv, g_strdup ("a"));
        g_ptr_array_add (argv, g_strdup ("-t7z"));
        g_ptr_array_add (argv, g_strdup ("-bd"));
        g_ptr_array_add (argv, g_strdup ("-bso0"));
        g_ptr_array_add (argv, g_strdup ("-bsp0"));
        g_ptr_array_add (argv, g_strdup ("--"));
        g_ptr_array_add (argv, g_strdup (archive_name));
        break;
    }

    for (i = 0; items[i] != NULL; i++) {
        if (format == SUPER_FILES_COMPRESS_ZIP) {
            g_ptr_array_add (argv, g_strconcat ("./", items[i], NULL));
        } else {
            g_ptr_array_add (argv, g_strdup (items[i]));
        }
    }

    g_ptr_array_add (argv, NULL);

    return (GStrv) g_ptr_array_free (argv, FALSE);
}

GStrv
super_files_compress_build_extract_argv (const char  *archive_path,
                                         const char  *password,
                                         GError     **error)
{
    GPtrArray *argv;
    const char *ext;
    char *program;
    gboolean is_zip;

    ext = find_archive_extension (archive_path);
    is_zip = ext != NULL && g_ascii_strcasecmp (ext, ".zip") == 0;
    argv = g_ptr_array_new ();

    /* With a password, prefer 7z: it also handles AES-encrypted zips. */
    if (is_zip && password != NULL &&
        (program = find_7z ()) == NULL &&
        (program = g_find_program_in_path ("unzip")) != NULL) {
        g_ptr_array_add (argv, program);
        g_ptr_array_add (argv, g_strdup ("-q"));
        g_ptr_array_add (argv, g_strconcat ("-P", password, NULL));
        g_ptr_array_add (argv, g_strdup (archive_path));
    } else if (is_zip && password == NULL &&
               (program = g_find_program_in_path ("unzip")) != NULL) {
        g_ptr_array_add (argv, program);
        g_ptr_array_add (argv, g_strdup ("-q"));
        g_ptr_array_add (argv, g_strdup (archive_path));
    } else if (ext != NULL &&
               (g_str_has_prefix (ext, ".tar") || g_str_has_prefix (ext, ".t"))) {
        program = require_program ("tar", error);
        if (program == NULL) {
            g_ptr_array_free (argv, TRUE);
            return NULL;
        }
        g_ptr_array_add (argv, program);
        g_ptr_array_add (argv, g_strdup ("-xf"));
        g_ptr_array_add (argv, g_strdup (archive_path));
    } else {
        program = require_program ("7z", error);
        if (program == NULL) {
            g_ptr_array_free (argv, TRUE);
            return NULL;
        }
        g_ptr_array_add (argv, program);
        g_ptr_array_add (argv, g_strdup ("x"));
        g_ptr_array_add (argv, g_strdup ("-y"));
        g_ptr_array_add (argv, g_strdup ("-bd"));
        g_ptr_array_add (argv, g_strdup ("-bso0"));
        g_ptr_array_add (argv, g_strdup ("-bsp0"));
        /* An empty password makes 7z fail instead of prompting. */
        g_ptr_array_add (argv, g_strconcat ("-p", password != NULL ? password : "", NULL));
        g_ptr_array_add (argv, g_strdup ("--"));
        g_ptr_array_add (argv, g_strdup (archive_path));
    }

    g_ptr_array_add (argv, NULL);

    return (GStrv) g_ptr_array_free (argv, FALSE);
}

gboolean
super_files_compress_output_wants_password (const char *output)
{
    char *lower;
    gboolean wants;

    if (output == NULL) {
        return FALSE;
    }

    /* unzip: "unable to get password", "incorrect password";
     * 7z: "Wrong password", "Can not open encrypted archive". */
    lower = g_ascii_strdown (output, -1);
    wants = strstr (lower, "password") != NULL ||
            strstr (lower, "encrypted archive") != NULL;
    g_free (lower);

    return wants;
}

/* ------------------------------------------------------------------------ */
/* Running jobs                                                             */

static void ask_password (GtkWidget *parent, GFile *archive, gboolean wrong_password);

typedef struct {
    GtkWidget *parent;        /* weak */
    GtkWidget *progress_window;
    GtkWidget *progress_bar;
    guint pulse_id;
    GSubprocess *process;
    GCancellable *cancellable;
    GFile *output;            /* archive file or extraction folder */
    GFile *archive;           /* archive being extracted, or NULL */
    gboolean had_password;
    char *error_title;
} Job;

static void
delete_recursively (GFile *file)
{
    GFileEnumerator *enumerator;

    enumerator = g_file_enumerate_children (file,
                                            G_FILE_ATTRIBUTE_STANDARD_NAME,
                                            G_FILE_QUERY_INFO_NOFOLLOW_SYMLINKS,
                                            NULL, NULL);
    if (enumerator != NULL) {
        GFileInfo *info;

        while ((info = g_file_enumerator_next_file (enumerator, NULL, NULL)) != NULL) {
            GFile *child = g_file_get_child (file, g_file_info_get_name (info));

            delete_recursively (child);
            g_object_unref (child);
            g_object_unref (info);
        }

        g_object_unref (enumerator);
    }

    g_file_delete (file, NULL, NULL);
}

static void
job_free (Job *job)
{
    if (job->pulse_id != 0) {
        g_source_remove (job->pulse_id);
    }

    if (job->progress_window != NULL) {
        gtk_widget_destroy (job->progress_window);
    }

    if (job->parent != NULL) {
        g_object_remove_weak_pointer (G_OBJECT (job->parent), (gpointer *) &job->parent);
    }

    g_clear_object (&job->process);
    g_clear_object (&job->cancellable);
    g_clear_object (&job->output);
    g_clear_object (&job->archive);
    g_free (job->error_title);
    g_free (job);
}

static void
show_error (GtkWidget  *parent,
            const char *title,
            const char *details)
{
    GtkWidget *dialog;
    char *trimmed = NULL;

    if (details != NULL && g_utf8_strlen (details, -1) > STDERR_MAX_CHARS) {
        char *head = g_utf8_substring (details, 0, STDERR_MAX_CHARS);

        trimmed = g_strconcat (head, "…", NULL);
        g_free (head);
        details = trimmed;
    }

    dialog = gtk_message_dialog_new (parent != NULL ? GTK_WINDOW (parent) : NULL,
                                     GTK_DIALOG_DESTROY_WITH_PARENT,
                                     GTK_MESSAGE_ERROR,
                                     GTK_BUTTONS_CLOSE,
                                     "%s", title);
    if (details != NULL && details[0] != '\0') {
        gtk_message_dialog_format_secondary_text (GTK_MESSAGE_DIALOG (dialog), "%s", details);
    }

    g_signal_connect (dialog, "response", G_CALLBACK (gtk_widget_destroy), NULL);
    gtk_widget_show (dialog);
    g_free (trimmed);
}

static gboolean
pulse_cb (gpointer user_data)
{
    Job *job = user_data;

    gtk_progress_bar_pulse (GTK_PROGRESS_BAR (job->progress_bar));

    return G_SOURCE_CONTINUE;
}

static void
cancel_clicked_cb (GtkButton *button,
                   gpointer   user_data)
{
    Job *job = user_data;

    g_cancellable_cancel (job->cancellable);

    if (job->process != NULL) {
        g_subprocess_force_exit (job->process);
    }
}

static gboolean
progress_delete_event_cb (GtkWidget *widget,
                          GdkEvent  *event,
                          gpointer   user_data)
{
    cancel_clicked_cb (NULL, user_data);

    return TRUE;
}

static void
show_progress (Job        *job,
               const char *message)
{
    GtkWidget *box, *label, *button;

    job->progress_window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title (GTK_WINDOW (job->progress_window), message);
    gtk_window_set_default_size (GTK_WINDOW (job->progress_window), 360, -1);
    gtk_window_set_resizable (GTK_WINDOW (job->progress_window), FALSE);
    if (job->parent != NULL) {
        gtk_window_set_transient_for (GTK_WINDOW (job->progress_window), GTK_WINDOW (job->parent));
    }

    box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 12);
    gtk_container_set_border_width (GTK_CONTAINER (box), 18);

    label = gtk_label_new (message);
    gtk_label_set_xalign (GTK_LABEL (label), 0.0);
    gtk_label_set_ellipsize (GTK_LABEL (label), PANGO_ELLIPSIZE_MIDDLE);
    gtk_box_pack_start (GTK_BOX (box), label, FALSE, FALSE, 0);

    job->progress_bar = gtk_progress_bar_new ();
    gtk_box_pack_start (GTK_BOX (box), job->progress_bar, FALSE, FALSE, 0);

    button = gtk_button_new_with_mnemonic (_("_Cancel"));
    gtk_widget_set_halign (button, GTK_ALIGN_END);
    gtk_box_pack_start (GTK_BOX (box), button, FALSE, FALSE, 0);

    g_signal_connect (button, "clicked", G_CALLBACK (cancel_clicked_cb), job);
    g_signal_connect (job->progress_window, "delete-event",
                      G_CALLBACK (progress_delete_event_cb), job);

    gtk_container_add (GTK_CONTAINER (job->progress_window), box);
    gtk_widget_show_all (job->progress_window);

    job->pulse_id = g_timeout_add (100, pulse_cb, job);
}

static void
communicate_cb (GObject      *source,
                GAsyncResult *result,
                gpointer      user_data)
{
    Job *job = user_data;
    GError *error = NULL;
    char *output_buf = NULL;
    gboolean ok;
    gboolean cancelled;

    /* stderr is merged into stdout. */
    ok = g_subprocess_communicate_utf8_finish (G_SUBPROCESS (source), result,
                                               &output_buf, NULL, &error);
    cancelled = g_cancellable_is_cancelled (job->cancellable);

    if (ok && !cancelled) {
        /* Wait already happened inside communicate(). */
        ok = g_subprocess_get_if_exited (job->process) &&
             g_subprocess_get_exit_status (job->process) == 0;
    }

    if (!ok || cancelled) {
        delete_recursively (job->output);

        if (!cancelled && error == NULL && job->archive != NULL &&
            super_files_compress_output_wants_password (output_buf)) {
            ask_password (job->parent, job->archive, job->had_password);
        } else if (!cancelled) {
            show_error (job->parent, job->error_title,
                        error != NULL ? error->message : output_buf);
        }
    }

    g_clear_error (&error);
    g_free (output_buf);
    job_free (job);
}

static void
run_job (GtkWindow   *parent,
         GFile       *cwd,
         GStrv        argv,
         GFile       *output,
         const char  *progress_message,
         const char  *error_title,
         GFile       *archive,
         gboolean     had_password)
{
    GSubprocessLauncher *launcher;
    GError *error = NULL;
    char *cwd_path;
    Job *job;

    job = g_new0 (Job, 1);
    job->parent = parent != NULL ? GTK_WIDGET (parent) : NULL;
    if (job->parent != NULL) {
        g_object_add_weak_pointer (G_OBJECT (job->parent), (gpointer *) &job->parent);
    }
    job->cancellable = g_cancellable_new ();
    job->output = g_object_ref (output);
    job->error_title = g_strdup (error_title);
    job->archive = archive != NULL ? g_object_ref (archive) : NULL;
    job->had_password = had_password;

    /* unzip reports password problems on stdout, so read both streams. */
    launcher = g_subprocess_launcher_new (G_SUBPROCESS_FLAGS_STDIN_PIPE |
                                          G_SUBPROCESS_FLAGS_STDOUT_PIPE |
                                          G_SUBPROCESS_FLAGS_STDERR_MERGE);
    cwd_path = g_file_get_path (cwd);
    g_subprocess_launcher_set_cwd (launcher, cwd_path);
    /* Untranslated tool output is easier to read in error dialogs. */
    g_subprocess_launcher_setenv (launcher, "LC_ALL", "C.UTF-8", TRUE);

    job->process = g_subprocess_launcher_spawnv (launcher,
                                                 (const char * const *) argv,
                                                 &error);
    g_object_unref (launcher);
    g_free (cwd_path);

    if (job->process == NULL) {
        delete_recursively (job->output);
        show_error (job->parent, error_title, error->message);
        g_error_free (error);
        job_free (job);
        return;
    }

    show_progress (job, progress_message);

    /* Empty stdin: tools that want a password fail instead of hanging. */
    g_subprocess_communicate_utf8_async (job->process, NULL, job->cancellable,
                                         communicate_cb, job);
}

/* ------------------------------------------------------------------------ */
/* Compress dialog                                                          */

typedef struct {
    GtkWidget *dialog;
    GtkWidget *name_entry;
    GtkWidget *format_combo;
    GtkWidget *password_label;
    GtkWidget *password_entry;
    GtkWidget *error_label;
    GFile *dest_dir;
    GList *files;
} CompressDialog;

static const struct {
    SuperFilesCompressFormat format;
    const char *id;
    const char *extension;
    const char *label;
} formats[] = {
    { SUPER_FILES_COMPRESS_ZIP, "zip", ".zip", N_(".zip — Compatible with all operating systems") },
    { SUPER_FILES_COMPRESS_ZIP_ENCRYPTED, "zip-encrypted", ".zip", N_(".zip (password protected)") },
    { SUPER_FILES_COMPRESS_TAR_XZ, "tar.xz", ".tar.xz", N_(".tar.xz — Smaller archives, Linux and Mac only") },
    { SUPER_FILES_COMPRESS_7Z, "7z", ".7z", N_(".7z — Smaller archives, needs 7-Zip on other systems") },
};

static int
selected_format_index (CompressDialog *data)
{
    int i = gtk_combo_box_get_active (GTK_COMBO_BOX (data->format_combo));

    return i < 0 ? 0 : i;
}

static void
compress_dialog_free (CompressDialog *data)
{
    g_object_unref (data->dest_dir);
    g_list_free_full (data->files, g_object_unref);
    g_free (data);
}

static void
format_changed_cb (GtkComboBox *combo,
                   gpointer     user_data)
{
    CompressDialog *data = user_data;
    gboolean encrypted;

    encrypted = formats[selected_format_index (data)].format == SUPER_FILES_COMPRESS_ZIP_ENCRYPTED;
    gtk_widget_set_visible (data->password_label, encrypted);
    gtk_widget_set_visible (data->password_entry, encrypted);
    gtk_label_set_text (GTK_LABEL (data->error_label), "");
}

static void
set_dialog_error (CompressDialog *data,
                  const char     *message)
{
    gtk_label_set_text (GTK_LABEL (data->error_label), message);
    gtk_widget_show (data->error_label);
}

static gboolean
start_compress (CompressDialog *data)
{
    const char *name, *password;
    char *archive_name, *message, *title;
    GFile *archive;
    GPtrArray *items;
    GStrv argv;
    GError *error = NULL;
    GList *l;
    int idx;

    idx = selected_format_index (data);
    name = gtk_entry_get_text (GTK_ENTRY (data->name_entry));
    password = gtk_entry_get_text (GTK_ENTRY (data->password_entry));

    {
        char *stripped = g_strstrip (g_strdup (name));
        gboolean empty = stripped[0] == '\0';

        g_free (stripped);
        if (empty) {
            set_dialog_error (data, _("Archive name cannot be empty."));
            return FALSE;
        }
    }

    if (strchr (name, '/') != NULL) {
        set_dialog_error (data, _("Archive names cannot contain “/”."));
        return FALSE;
    }

    if (g_strcmp0 (name, ".") == 0 || g_strcmp0 (name, "..") == 0) {
        set_dialog_error (data, _("This name is not allowed."));
        return FALSE;
    }

    if (formats[idx].format == SUPER_FILES_COMPRESS_ZIP_ENCRYPTED && password[0] == '\0') {
        set_dialog_error (data, _("Enter a password for the archive."));
        return FALSE;
    }

    archive_name = g_strconcat (name, formats[idx].extension, NULL);
    archive = g_file_get_child (data->dest_dir, archive_name);

    if (g_file_query_exists (archive, NULL)) {
        char *msg = g_strdup_printf (_("“%s” already exists. Choose another name."), archive_name);

        set_dialog_error (data, msg);
        g_free (msg);
        g_free (archive_name);
        g_object_unref (archive);
        return FALSE;
    }

    items = g_ptr_array_new_with_free_func (g_free);
    for (l = data->files; l != NULL; l = l->next) {
        g_ptr_array_add (items, g_file_get_basename (G_FILE (l->data)));
    }
    g_ptr_array_add (items, NULL);

    argv = super_files_compress_build_argv (formats[idx].format, archive_name,
                                            (const char * const *) items->pdata,
                                            password, &error);
    g_ptr_array_free (items, TRUE);

    if (argv == NULL) {
        set_dialog_error (data, error->message);
        g_error_free (error);
        g_free (archive_name);
        g_object_unref (archive);
        return FALSE;
    }

    message = g_strdup_printf (_("Compressing files into “%s”"), archive_name);
    title = g_strdup_printf (_("Could not create “%s”"), archive_name);

    run_job (gtk_window_get_transient_for (GTK_WINDOW (data->dialog)),
             data->dest_dir, argv, archive, message, title, NULL, FALSE);

    g_free (message);
    g_free (title);
    g_strfreev (argv);
    g_free (archive_name);
    g_object_unref (archive);

    return TRUE;
}

static void
compress_response_cb (GtkDialog *dialog,
                      int        response,
                      gpointer   user_data)
{
    CompressDialog *data = user_data;

    if (response == GTK_RESPONSE_OK && !start_compress (data)) {
        return;
    }

    gtk_widget_destroy (GTK_WIDGET (dialog));
    compress_dialog_free (data);
}

static void
name_changed_cb (GtkEditable *editable,
                 gpointer     user_data)
{
    CompressDialog *data = user_data;

    gtk_label_set_text (GTK_LABEL (data->error_label), "");
}

void
super_files_compress_show_dialog (GtkWindow *parent,
                                  GFile     *dest_dir,
                                  GList     *files)
{
    CompressDialog *data;
    GtkWidget *content, *grid, *label;
    char *default_name;
    guint i;

    g_return_if_fail (G_IS_FILE (dest_dir));
    g_return_if_fail (files != NULL);

    data = g_new0 (CompressDialog, 1);
    data->dest_dir = g_object_ref (dest_dir);
    data->files = g_list_copy_deep (files, (GCopyFunc) g_object_ref, NULL);

    if (files->next == NULL) {
        char *basename = g_file_get_basename (G_FILE (files->data));
        char *stem = super_files_compress_strip_archive_extension (basename);
        char *dot = strrchr (stem, '.');

        /* "report.pdf" -> "report"; folders and ".hidden" names keep their dots. */
        if (dot != NULL && dot != stem &&
            g_file_query_file_type (G_FILE (files->data), G_FILE_QUERY_INFO_NONE, NULL) != G_FILE_TYPE_DIRECTORY) {
            *dot = '\0';
        }

        default_name = stem;
        g_free (basename);
    } else {
        default_name = g_strdup (_("Archive"));
    }

    data->dialog = gtk_dialog_new_with_buttons (_("Create Archive"),
                                                parent,
                                                GTK_DIALOG_MODAL |
                                                GTK_DIALOG_DESTROY_WITH_PARENT |
                                                GTK_DIALOG_USE_HEADER_BAR,
                                                _("_Cancel"), GTK_RESPONSE_CANCEL,
                                                _("C_reate"), GTK_RESPONSE_OK,
                                                NULL);
    gtk_dialog_set_default_response (GTK_DIALOG (data->dialog), GTK_RESPONSE_OK);
    gtk_window_set_resizable (GTK_WINDOW (data->dialog), FALSE);
    gtk_style_context_add_class (gtk_widget_get_style_context (
        gtk_dialog_get_widget_for_response (GTK_DIALOG (data->dialog), GTK_RESPONSE_OK)),
        "suggested-action");

    content = gtk_dialog_get_content_area (GTK_DIALOG (data->dialog));
    grid = gtk_grid_new ();
    gtk_grid_set_row_spacing (GTK_GRID (grid), 6);
    gtk_grid_set_column_spacing (GTK_GRID (grid), 12);
    gtk_container_set_border_width (GTK_CONTAINER (grid), 18);
    gtk_box_pack_start (GTK_BOX (content), grid, TRUE, TRUE, 0);

    label = gtk_label_new_with_mnemonic (_("Archive _name"));
    gtk_label_set_xalign (GTK_LABEL (label), 0.0);
    gtk_style_context_add_class (gtk_widget_get_style_context (label), "dim-label");
    gtk_grid_attach (GTK_GRID (grid), label, 0, 0, 1, 1);

    data->name_entry = gtk_entry_new ();
    gtk_entry_set_text (GTK_ENTRY (data->name_entry), default_name);
    gtk_entry_set_activates_default (GTK_ENTRY (data->name_entry), TRUE);
    gtk_entry_set_width_chars (GTK_ENTRY (data->name_entry), 36);
    gtk_label_set_mnemonic_widget (GTK_LABEL (label), data->name_entry);
    gtk_grid_attach (GTK_GRID (grid), data->name_entry, 0, 1, 1, 1);

    data->format_combo = gtk_combo_box_text_new ();
    for (i = 0; i < G_N_ELEMENTS (formats); i++) {
        gtk_combo_box_text_append (GTK_COMBO_BOX_TEXT (data->format_combo),
                                   formats[i].id, _(formats[i].label));
    }
    gtk_combo_box_set_active (GTK_COMBO_BOX (data->format_combo), 0);
    gtk_grid_attach (GTK_GRID (grid), data->format_combo, 0, 2, 1, 1);

    data->password_label = gtk_label_new_with_mnemonic (_("_Password"));
    gtk_label_set_xalign (GTK_LABEL (data->password_label), 0.0);
    gtk_style_context_add_class (gtk_widget_get_style_context (data->password_label), "dim-label");
    gtk_widget_set_margin_top (data->password_label, 6);
    gtk_grid_attach (GTK_GRID (grid), data->password_label, 0, 3, 1, 1);

    data->password_entry = gtk_entry_new ();
    gtk_entry_set_visibility (GTK_ENTRY (data->password_entry), FALSE);
    gtk_entry_set_input_purpose (GTK_ENTRY (data->password_entry), GTK_INPUT_PURPOSE_PASSWORD);
    gtk_entry_set_activates_default (GTK_ENTRY (data->password_entry), TRUE);
    gtk_label_set_mnemonic_widget (GTK_LABEL (data->password_label), data->password_entry);
    gtk_grid_attach (GTK_GRID (grid), data->password_entry, 0, 4, 1, 1);

    data->error_label = gtk_label_new (NULL);
    gtk_label_set_xalign (GTK_LABEL (data->error_label), 0.0);
    gtk_label_set_line_wrap (GTK_LABEL (data->error_label), TRUE);
    gtk_style_context_add_class (gtk_widget_get_style_context (data->error_label), "error");
    gtk_grid_attach (GTK_GRID (grid), data->error_label, 0, 5, 1, 1);

    g_signal_connect (data->format_combo, "changed", G_CALLBACK (format_changed_cb), data);
    g_signal_connect (data->name_entry, "changed", G_CALLBACK (name_changed_cb), data);
    g_signal_connect (data->dialog, "response", G_CALLBACK (compress_response_cb), data);

    gtk_widget_show_all (data->dialog);
    gtk_widget_hide (data->password_label);
    gtk_widget_hide (data->password_entry);
    gtk_widget_hide (data->error_label);

    gtk_widget_grab_focus (data->name_entry);
    gtk_editable_select_region (GTK_EDITABLE (data->name_entry), 0, -1);

    g_free (default_name);
}

/* ------------------------------------------------------------------------ */
/* Extract Here                                                             */

static void
extract_one (GtkWindow  *parent,
             GFile      *archive,
             const char *password)
{
    GFile *parent_dir, *target;
    char *basename, *stem, *folder_name, *archive_path, *message, *title;
    GStrv argv;
    GError *error = NULL;

    basename = g_file_get_basename (archive);
    title = g_strdup_printf (_("Could not extract “%s”"), basename);
    archive_path = g_file_get_path (archive);
    parent_dir = g_file_get_parent (archive);

    if (archive_path == NULL || parent_dir == NULL) {
        show_error (parent != NULL ? GTK_WIDGET (parent) : NULL, title,
                    _("Only local files can be extracted."));
        goto out;
    }

    argv = super_files_compress_build_extract_argv (archive_path, password, &error);
    if (argv == NULL) {
        show_error (parent != NULL ? GTK_WIDGET (parent) : NULL, title, error->message);
        g_error_free (error);
        goto out;
    }

    stem = super_files_compress_strip_archive_extension (basename);
    folder_name = super_files_compress_unique_name (parent_dir, stem, "");
    target = g_file_get_child (parent_dir, folder_name);

    if (!g_file_make_directory (target, NULL, &error)) {
        show_error (parent != NULL ? GTK_WIDGET (parent) : NULL, title, error->message);
        g_error_free (error);
    } else {
        message = g_strdup_printf (_("Extracting “%s”"), basename);
        run_job (parent, target, argv, target, message, title,
                 archive, password != NULL);
        g_free (message);
    }

    g_object_unref (target);
    g_free (folder_name);
    g_free (stem);
    g_strfreev (argv);

out:
    g_clear_object (&parent_dir);
    g_free (archive_path);
    g_free (title);
    g_free (basename);
}

void
super_files_compress_extract_here (GtkWindow *parent,
                                   GList     *archives)
{
    GList *l;

    for (l = archives; l != NULL; l = l->next) {
        extract_one (parent, G_FILE (l->data), NULL);
    }
}

/* ------------------------------------------------------------------------ */
/* Password prompt                                                          */

typedef struct {
    GtkWidget *entry;
    GFile *archive;
} PasswordDialog;

static void
password_response_cb (GtkDialog *dialog,
                      int        response,
                      gpointer   user_data)
{
    PasswordDialog *data = user_data;
    GtkWindow *parent = gtk_window_get_transient_for (GTK_WINDOW (dialog));

    if (response == GTK_RESPONSE_OK) {
        const char *password = gtk_entry_get_text (GTK_ENTRY (data->entry));

        if (password[0] == '\0') {
            gtk_widget_grab_focus (data->entry);
            return;
        }

        extract_one (parent, data->archive, password);
    }

    gtk_widget_destroy (GTK_WIDGET (dialog));
    g_object_unref (data->archive);
    g_free (data);
}

static void
ask_password (GtkWidget *parent,
              GFile     *archive,
              gboolean   wrong_password)
{
    PasswordDialog *data;
    GtkWidget *dialog, *content, *box, *label, *hint;
    char *basename, *markup;

    basename = g_file_get_basename (archive);

    data = g_new0 (PasswordDialog, 1);
    data->archive = g_object_ref (archive);

    dialog = gtk_dialog_new_with_buttons (_("Password Required"),
                                          parent != NULL ? GTK_WINDOW (parent) : NULL,
                                          GTK_DIALOG_MODAL |
                                          GTK_DIALOG_DESTROY_WITH_PARENT |
                                          GTK_DIALOG_USE_HEADER_BAR,
                                          _("_Cancel"), GTK_RESPONSE_CANCEL,
                                          _("_Extract"), GTK_RESPONSE_OK,
                                          NULL);
    gtk_dialog_set_default_response (GTK_DIALOG (dialog), GTK_RESPONSE_OK);
    gtk_window_set_resizable (GTK_WINDOW (dialog), FALSE);
    gtk_style_context_add_class (gtk_widget_get_style_context (
        gtk_dialog_get_widget_for_response (GTK_DIALOG (dialog), GTK_RESPONSE_OK)),
        "suggested-action");

    content = gtk_dialog_get_content_area (GTK_DIALOG (dialog));
    box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width (GTK_CONTAINER (box), 18);
    gtk_box_pack_start (GTK_BOX (content), box, TRUE, TRUE, 0);

    label = gtk_label_new (NULL);
    markup = g_markup_printf_escaped (_("“%s” is password protected."), basename);
    gtk_label_set_markup (GTK_LABEL (label), markup);
    gtk_label_set_xalign (GTK_LABEL (label), 0.0);
    gtk_label_set_line_wrap (GTK_LABEL (label), TRUE);
    gtk_label_set_max_width_chars (GTK_LABEL (label), 40);
    gtk_box_pack_start (GTK_BOX (box), label, FALSE, FALSE, 0);

    data->entry = gtk_entry_new ();
    gtk_entry_set_visibility (GTK_ENTRY (data->entry), FALSE);
    gtk_entry_set_input_purpose (GTK_ENTRY (data->entry), GTK_INPUT_PURPOSE_PASSWORD);
    gtk_entry_set_activates_default (GTK_ENTRY (data->entry), TRUE);
    gtk_entry_set_placeholder_text (GTK_ENTRY (data->entry), _("Password"));
    gtk_entry_set_width_chars (GTK_ENTRY (data->entry), 32);
    gtk_box_pack_start (GTK_BOX (box), data->entry, FALSE, FALSE, 0);

    if (wrong_password) {
        hint = gtk_label_new (_("Wrong password. Try again."));
        gtk_label_set_xalign (GTK_LABEL (hint), 0.0);
        gtk_style_context_add_class (gtk_widget_get_style_context (hint), "error");
        gtk_box_pack_start (GTK_BOX (box), hint, FALSE, FALSE, 0);
    }

    g_signal_connect (dialog, "response", G_CALLBACK (password_response_cb), data);
    gtk_widget_show_all (dialog);
    gtk_widget_grab_focus (data->entry);

    g_free (markup);
    g_free (basename);
}
