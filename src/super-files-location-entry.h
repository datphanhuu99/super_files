/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/*
 * Super Files
 *
 * Copyright (C) 2000 Eazel, Inc.
 *
 * Super Files is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * Super Files is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program; see the file COPYING.  If not,
 * write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Author: Maciej Stachowiak <mjs@eazel.com>
 *         Ettore Perazzoli <ettore@gnu.org>
 */

#ifndef SUPER_FILES_LOCATION_ENTRY_H
#define SUPER_FILES_LOCATION_ENTRY_H

#include <libsuper-files-private/super-files-entry.h>

#define SUPER_FILES_TYPE_LOCATION_ENTRY super_files_location_entry_get_type()
#define SUPER_FILES_LOCATION_ENTRY(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_LOCATION_ENTRY, SuperFilesLocationEntry))
#define SUPER_FILES_LOCATION_ENTRY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_LOCATION_ENTRY, SuperFilesLocationEntryClass))
#define SUPER_FILES_IS_LOCATION_ENTRY(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_LOCATION_ENTRY))
#define SUPER_FILES_IS_LOCATION_ENTRY_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_LOCATION_ENTRY))
#define SUPER_FILES_LOCATION_ENTRY_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_LOCATION_ENTRY, SuperFilesLocationEntryClass))

typedef struct SuperFilesLocationEntryDetails SuperFilesLocationEntryDetails;

typedef struct SuperFilesLocationEntry {
	SuperFilesEntry parent;
	SuperFilesLocationEntryDetails *details;
} SuperFilesLocationEntry;

typedef struct {
	SuperFilesEntryClass parent_class;
} SuperFilesLocationEntryClass;

typedef enum {
	SUPER_FILES_LOCATION_ENTRY_ACTION_GOTO,
	SUPER_FILES_LOCATION_ENTRY_ACTION_CLEAR
} SuperFilesLocationEntryAction;

GType      super_files_location_entry_get_type     	(void);
GtkWidget* super_files_location_entry_new          	(void);
void       super_files_location_entry_set_special_text     (SuperFilesLocationEntry *entry,
							 const char            *special_text);
void       super_files_location_entry_set_secondary_action (SuperFilesLocationEntry *entry,
							 SuperFilesLocationEntryAction secondary_action);
SuperFilesLocationEntryAction super_files_location_entry_get_secondary_action (SuperFilesLocationEntry *entry);
void       super_files_location_entry_update_current_location (SuperFilesLocationEntry *entry,
							    const char *path);

#endif /* SUPER_FILES_LOCATION_ENTRY_H */
