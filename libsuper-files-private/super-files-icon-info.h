#ifndef SUPER_FILES_ICON_INFO_H
#define SUPER_FILES_ICON_INFO_H

#include <glib-object.h>
#include <gdk-pixbuf/gdk-pixbuf.h>
#include <gdk/gdk.h>
#include <gio/gio.h>
#include <gtk/gtk.h>

G_BEGIN_DECLS

/* Names for Super Files's different zoom levels, from tiniest items to largest items */
typedef enum {
    SUPER_FILES_ZOOM_LEVEL_NULL = -1,
	SUPER_FILES_ZOOM_LEVEL_SMALLEST = 0,
	SUPER_FILES_ZOOM_LEVEL_SMALLER,
	SUPER_FILES_ZOOM_LEVEL_SMALL,
	SUPER_FILES_ZOOM_LEVEL_STANDARD,
	SUPER_FILES_ZOOM_LEVEL_LARGE,
	SUPER_FILES_ZOOM_LEVEL_LARGER,
	SUPER_FILES_ZOOM_LEVEL_LARGEST
} SuperFilesZoomLevel;

#define SUPER_FILES_ZOOM_LEVEL_N_ENTRIES (SUPER_FILES_ZOOM_LEVEL_LARGEST + 1)

/* Nominal icon sizes for each Super Files zoom level.
 * This scheme assumes that icons are designed to
 * fit in a square space, though each image needn't
 * be square. Since individual icons can be stretched,
 * each icon is not constrained to this nominal size.
 */

#define SUPER_FILES_COMPACT_FORCED_ICON_SIZE 16

#define SUPER_FILES_LIST_ICON_SIZE_SMALLEST 16
#define SUPER_FILES_LIST_ICON_SIZE_SMALLER  16
#define SUPER_FILES_LIST_ICON_SIZE_SMALL    24
#define SUPER_FILES_LIST_ICON_SIZE_STANDARD 32
#define SUPER_FILES_LIST_ICON_SIZE_LARGE    48
#define SUPER_FILES_LIST_ICON_SIZE_LARGER   72
#define SUPER_FILES_LIST_ICON_SIZE_LARGEST  96

#define SUPER_FILES_ICON_SIZE_SMALLEST 24
#define SUPER_FILES_ICON_SIZE_SMALLER  32
#define SUPER_FILES_ICON_SIZE_SMALL    48
#define SUPER_FILES_ICON_SIZE_STANDARD 64
#define SUPER_FILES_ICON_SIZE_LARGE    96
#define SUPER_FILES_ICON_SIZE_LARGER   128
#define SUPER_FILES_ICON_SIZE_LARGEST  256

#define SUPER_FILES_DESKTOP_ICON_SIZE_SMALLER 24
#define SUPER_FILES_DESKTOP_ICON_SIZE_SMALL 32
#define SUPER_FILES_DESKTOP_ICON_SIZE_STANDARD 48
#define SUPER_FILES_DESKTOP_ICON_SIZE_LARGE 64
#define SUPER_FILES_DESKTOP_ICON_SIZE_LARGER 96

#define SUPER_FILES_DESKTOP_TEXT_WIDTH_SMALLER 64
#define SUPER_FILES_DESKTOP_TEXT_WIDTH_SMALL 84
#define SUPER_FILES_DESKTOP_TEXT_WIDTH_STANDARD 110
#define SUPER_FILES_DESKTOP_TEXT_WIDTH_LARGE 150
#define SUPER_FILES_DESKTOP_TEXT_WIDTH_LARGER 200

#define SUPER_FILES_ICON_TEXT_WIDTH_SMALLEST  0
#define SUPER_FILES_ICON_TEXT_WIDTH_SMALLER   64
#define SUPER_FILES_ICON_TEXT_WIDTH_SMALL     84
#define SUPER_FILES_ICON_TEXT_WIDTH_STANDARD  110
#define SUPER_FILES_ICON_TEXT_WIDTH_LARGE     96
#define SUPER_FILES_ICON_TEXT_WIDTH_LARGER    128
#define SUPER_FILES_ICON_TEXT_WIDTH_LARGEST   256

/* Maximum size of an icon that the icon factory will ever produce */
#define SUPER_FILES_ICON_MAXIMUM_SIZE     320

typedef struct {
    gint ref_count;
    gboolean sole_owner;
    gint64 last_use_time;
    GdkPixbuf *pixbuf;

    char *icon_name;
    gint orig_scale;
} SuperFilesIconInfo;

SuperFilesIconInfo *    super_files_icon_info_ref                          (SuperFilesIconInfo      *icon);
void              super_files_icon_info_unref                        (SuperFilesIconInfo      *icon);
void              super_files_icon_info_clear                        (SuperFilesIconInfo     **info);
SuperFilesIconInfo *    super_files_icon_info_new_for_pixbuf               (GdkPixbuf         *pixbuf,
                                                               int                scale);
SuperFilesIconInfo *    super_files_icon_info_lookup                       (GIcon             *icon,
                                                               int                size,
                                                               int                scale);
SuperFilesIconInfo *    super_files_icon_info_lookup_from_name             (const char        *name,
                                                               int                size,
                                                               int                scale);
SuperFilesIconInfo *    super_files_icon_info_lookup_from_path             (const char        *path,
                                                               int                size,
                                                               int                scale);
gboolean              super_files_icon_info_is_fallback                  (SuperFilesIconInfo  *icon);
GdkPixbuf *           super_files_icon_info_get_pixbuf                   (SuperFilesIconInfo  *icon);
GdkPixbuf *           super_files_icon_info_get_pixbuf_nodefault         (SuperFilesIconInfo  *icon);
GdkPixbuf *           super_files_icon_info_get_pixbuf_nodefault_at_size (SuperFilesIconInfo  *icon,
								       gsize              forced_size);
GdkPixbuf *           super_files_icon_info_get_pixbuf_at_size           (SuperFilesIconInfo  *icon,
								       gsize              forced_size);
GdkPixbuf *           super_files_icon_info_get_desktop_pixbuf_at_size (SuperFilesIconInfo  *icon,
                                                                 gsize          max_height,
                                                                 gsize          max_width);
const char *          super_files_icon_info_get_used_name                (SuperFilesIconInfo  *icon);

void                  super_files_icon_info_clear_caches                 (void);

/* Relationship between zoom levels and icons sizes. */
guint super_files_get_icon_size_for_zoom_level          (SuperFilesZoomLevel  zoom_level);
guint super_files_get_icon_text_width_for_zoom_level    (SuperFilesZoomLevel  zoom_level);

guint super_files_get_list_icon_size_for_zoom_level     (SuperFilesZoomLevel  zoom_level);

guint super_files_get_desktop_icon_size_for_zoom_level  (SuperFilesZoomLevel  zoom_level);
guint super_files_get_desktop_text_width_for_zoom_level (SuperFilesZoomLevel  zoom_level);

gint  super_files_get_icon_size_for_stock_size          (GtkIconSize        size);
guint super_files_icon_get_emblem_size_for_icon_size    (guint              size);

GIcon * super_files_user_special_directory_get_gicon (GUserDirectory directory);


G_END_DECLS

#endif /* SUPER_FILES_ICON_INFO_H */

