/*
 * super-files-freedesktop-dbus: Implementation for the org.freedesktop DBus file-management interfaces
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
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 *
 * Authors: Akshay Gupta <kitallis@gmail.com>
 *          Federico Mena Quintero <federico@gnome.org>
 */


#ifndef __SUPER_FILES_FREEDESKTOP_DBUS_H__
#define __SUPER_FILES_FREEDESKTOP_DBUS_H__

#include <glib-object.h>

#define SUPER_FILES_TYPE_FREEDESKTOP_DBUS super_files_freedesktop_dbus_get_type()
#define SUPER_FILES_FREEDESKTOP_DBUS(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_FREEDESKTOP_DBUS, SuperFilesFreedesktopDBus))
#define SUPER_FILES_FREEDESKTOP_DBUS_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_FREEDESKTOP_DBUS, SuperFilesFreedesktopDBusClass))
#define SUPER_FILES_IS_FREEDESKTOP_DBUS(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_FREEDESKTOP_DBUS))
#define SUPER_FILES_IS_FREEDESKTOP_DBUS_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_FREEDESKTOP_DBUS))
#define SUPER_FILES_FREEDESKTOP_DBUS_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_FREEDESKTOP_DBUS, SuperFilesFreedesktopDBusClass))

typedef struct _SuperFilesFreedesktopDBus SuperFilesFreedesktopDBus;
typedef struct _SuperFilesFreedesktopDBusClass SuperFilesFreedesktopDBusClass;

GType super_files_freedesktop_dbus_get_type (void);
SuperFilesFreedesktopDBus * super_files_freedesktop_dbus_new (void);

void super_files_freedesktop_dbus_set_open_locations (SuperFilesFreedesktopDBus *fdb, const gchar **locations);

#endif /* __SUPER_FILES_FREEDESKTOP_DBUS_H__ */
