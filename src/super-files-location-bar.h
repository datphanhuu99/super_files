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

/* super-files-location-bar.h - Location bar for Super Files
 */

#ifndef SUPER_FILES_LOCATION_BAR_H
#define SUPER_FILES_LOCATION_BAR_H

#include <libsuper-files-private/super-files-entry.h>
#include <gtk/gtk.h>

#define SUPER_FILES_TYPE_LOCATION_BAR super_files_location_bar_get_type()
#define SUPER_FILES_LOCATION_BAR(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_LOCATION_BAR, SuperFilesLocationBar))
#define SUPER_FILES_LOCATION_BAR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_LOCATION_BAR, SuperFilesLocationBarClass))
#define SUPER_FILES_IS_LOCATION_BAR(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_LOCATION_BAR))
#define SUPER_FILES_IS_LOCATION_BAR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_LOCATION_BAR))
#define SUPER_FILES_LOCATION_BAR_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_LOCATION_BAR, SuperFilesLocationBarClass))

typedef struct SuperFilesLocationBarDetails SuperFilesLocationBarDetails;

typedef struct SuperFilesLocationBar {
	GtkBox parent;
	SuperFilesLocationBarDetails *details;
} SuperFilesLocationBar;

typedef struct {
	GtkBoxClass parent_class;

	/* for GtkBindingSet */
	void         (* cancel)           (SuperFilesLocationBar *bar);
} SuperFilesLocationBarClass;

GType      super_files_location_bar_get_type     	(void);
GtkWidget* super_files_location_bar_new          	(void);
SuperFilesEntry * super_files_location_bar_get_entry (SuperFilesLocationBar *location_bar);

void	super_files_location_bar_activate	 (SuperFilesLocationBar *bar);
void    super_files_location_bar_set_location     (SuperFilesLocationBar *bar,
						const char          *location);
gboolean super_files_location_bar_has_focus (SuperFilesLocationBar *location_bar);

#endif /* SUPER_FILES_LOCATION_BAR_H */
