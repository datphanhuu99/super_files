/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* SuperFilesEntry: one-line text editing widget. This consists of bug fixes
 * and other improvements to GtkEntry, and all the changes could be rolled
 * into GtkEntry some day.
 *
 * Copyright (C) 2000 Eazel, Inc.
 *
 * Author: John Sullivan <sullivan@eazel.com>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 */

#ifndef SUPER_FILES_ENTRY_H
#define SUPER_FILES_ENTRY_H

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_ENTRY super_files_entry_get_type()
#define SUPER_FILES_ENTRY(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_ENTRY, SuperFilesEntry))
#define SUPER_FILES_ENTRY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_ENTRY, SuperFilesEntryClass))
#define SUPER_FILES_IS_ENTRY(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_ENTRY))
#define SUPER_FILES_IS_ENTRY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_ENTRY))
#define SUPER_FILES_ENTRY_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_ENTRY, SuperFilesEntryClass))

typedef struct SuperFilesEntryDetails SuperFilesEntryDetails;

typedef struct {
	GtkEntry parent;
	SuperFilesEntryDetails *details;
} SuperFilesEntry;

typedef struct {
	GtkEntryClass parent_class;

	void (*user_changed)      (SuperFilesEntry *entry);
	void (*selection_changed) (SuperFilesEntry *entry);
} SuperFilesEntryClass;

GType       super_files_entry_get_type                 (void);
GtkWidget  *super_files_entry_new                      (void);
GtkWidget  *super_files_entry_new_with_max_length      (guint16        max);
void        super_files_entry_set_text                 (SuperFilesEntry *entry,
						     const char    *text);
void        super_files_entry_select_all               (SuperFilesEntry *entry);
void        super_files_entry_select_all_at_idle       (SuperFilesEntry *entry);
void        super_files_entry_set_special_tab_handling (SuperFilesEntry *entry,
						     gboolean       special_tab_handling);

G_END_DECLS

#endif /* SUPER_FILES_ENTRY_H */
