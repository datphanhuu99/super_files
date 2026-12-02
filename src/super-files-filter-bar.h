/* super-files-filter-bar.h
 *
 * Copyright (C) 2026 Linux Mint
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program; if not, see <http://www.gnu.org/licenses/>.
 */

#ifndef SUPER_FILES_FILTER_BAR_H
#define SUPER_FILES_FILTER_BAR_H

#include <gtk/gtk.h>

#define SUPER_FILES_TYPE_FILTER_BAR super_files_filter_bar_get_type ()

G_DECLARE_FINAL_TYPE (SuperFilesFilterBar, super_files_filter_bar, SUPER_FILES, FILTER_BAR, GtkBox)

GtkWidget  *super_files_filter_bar_new                    (void);
const char *super_files_filter_bar_get_text               (SuperFilesFilterBar *bar);
void        super_files_filter_bar_set_text               (SuperFilesFilterBar *bar,
                                                    const char    *text);
gboolean    super_files_filter_bar_has_preedit            (SuperFilesFilterBar *bar);
gboolean    super_files_filter_bar_filter_key_event       (SuperFilesFilterBar *bar,
                                                    GdkEventKey   *event);
void        super_files_filter_bar_set_client_widget      (SuperFilesFilterBar *bar,
                                                    GtkWidget     *widget);
void        super_files_filter_bar_reset_im               (SuperFilesFilterBar *bar);
void        super_files_filter_bar_set_im_focus           (SuperFilesFilterBar *bar,
                                                    gboolean       focused);
void        super_files_filter_bar_update_cursor_location (SuperFilesFilterBar *bar);

#endif /* SUPER_FILES_FILTER_BAR_H */
