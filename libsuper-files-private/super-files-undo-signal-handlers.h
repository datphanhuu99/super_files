/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* Signal handlers to enable undo in Gtk Widgets.
 *
 * Copyright (C) 2000 Eazel, Inc.
 *
 * Author: Gene Z. Ragan <gzr@eazel.com>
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

#ifndef SUPER_FILES_UNDO_SIGNAL_HANDLERS_H
#define SUPER_FILES_UNDO_SIGNAL_HANDLERS_H

#include <libsuper-files-private/super-files-entry.h>

void super_files_undo_set_up_super_files_entry_for_undo 	(SuperFilesEntry	*entry);
void super_files_undo_tear_down_super_files_entry_for_undo 	(SuperFilesEntry	*entry);
void super_files_undo_set_up_editable_for_undo 		(GtkEditable 	*editable);
void super_files_undo_tear_down_editable_for_undo 		(GtkEditable 	*editable);

#endif /* SUPER_FILES_UNDO_SIGNAL_HANDLERS_H */
