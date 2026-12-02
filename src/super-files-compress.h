/* super-files-compress.h - Nautilus-style Compress and Extract Here.
 *
 * Archives are created and extracted by external tools (zip, tar, 7z, unzip)
 * run asynchronously through GSubprocess, never through a shell.
 */

#ifndef SUPER_FILES_COMPRESS_H
#define SUPER_FILES_COMPRESS_H

#include <gtk/gtk.h>

G_BEGIN_DECLS

typedef enum {
    SUPER_FILES_COMPRESS_ZIP,
    SUPER_FILES_COMPRESS_ZIP_ENCRYPTED,
    SUPER_FILES_COMPRESS_TAR_XZ,
    SUPER_FILES_COMPRESS_7Z,
} SuperFilesCompressFormat;

/* TRUE when @basename has an archive extension that "Extract Here" handles. */
gboolean super_files_compress_is_archive_name (const char *basename);

/* Strips a known archive extension (".tar.gz", ".zip", ...) from @basename. */
char *super_files_compress_strip_archive_extension (const char *basename);

/* Returns "@base@suffix", or "@base (N)@suffix" when that name already exists
 * in @dir. @suffix may be "" (for folders). */
char *super_files_compress_unique_name (GFile      *dir,
                                        const char *base,
                                        const char *suffix);

/* Builds the argv for creating @archive_name from @items (basenames relative
 * to the working directory). Returns NULL and sets @error when the tool is
 * missing. */
GStrv super_files_compress_build_argv (SuperFilesCompressFormat   format,
                                       const char                *archive_name,
                                       const char * const        *items,
                                       const char                *password,
                                       GError                   **error);

/* Builds the argv for extracting the absolute @archive_path into the working
 * directory. @password may be NULL; an encrypted archive then fails fast
 * instead of prompting on a terminal. */
GStrv super_files_compress_build_extract_argv (const char  *archive_path,
                                               const char  *password,
                                               GError     **error);

/* TRUE when a tool's output says the archive needs a (different) password. */
gboolean super_files_compress_output_wants_password (const char *output);

/* Opens the Compress dialog for @files (GFile list, all in @dest_dir). */
void super_files_compress_show_dialog (GtkWindow *parent,
                                       GFile     *dest_dir,
                                       GList     *files);

/* Extracts each archive (GFile list) into a new folder next to it. */
void super_files_compress_extract_here (GtkWindow *parent,
                                        GList     *archives);

G_END_DECLS

#endif /* SUPER_FILES_COMPRESS_H */
