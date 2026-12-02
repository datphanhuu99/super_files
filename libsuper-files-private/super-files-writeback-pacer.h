/* -*- Mode: C; indent-tabs-mode: nil; c-basic-offset: 4; tab-width: 4 -*- */

/*
   super-files-writeback-pacer.h - keeps copies to slow destinations in step
   with the device

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2 of the
   License, or (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   General Public License for more details.

   You should have received a copy of the GNU General Public
   License along with this program; if not, write to the
   Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
   Boston, MA 02110-1335, USA.
*/

#ifndef __SUPER_FILES_WRITEBACK_PACER_H__
#define __SUPER_FILES_WRITEBACK_PACER_H__

#include <gio/gio.h>

typedef struct SuperFilesWritebackPacer SuperFilesWritebackPacer;

/* Returns NULL unless the directory is on a removable drive, a network
 * filesystem or a FUSE mount not backed by a block device. The
 * SUPER_FILES_DISABLE/FORCE_WRITEBACK_PACING variables override this. Syncs the
 * filesystem before returning, so errors from before the job aren't
 * reported. Waits stop when the cancellable is cancelled. */
SuperFilesWritebackPacer *super_files_writeback_pacer_new    (GFile               *directory,
                                                 GCancellable        *cancellable);

/* When a window fills, waits for the previous one to sync. A failed sync is
 * reported once per pacer, by this or by finish. */
gboolean            super_files_writeback_pacer_add    (SuperFilesWritebackPacer  *pacer,
                                                 goffset              bytes_written,
                                                 GError             **error);

/* Waits for everything written to reach the device, unless cancelled, then
 * frees the pacer. A sync still running at cancel time isn't checked. */
gboolean            super_files_writeback_pacer_finish (SuperFilesWritebackPacer  *pacer,
                                                 GError             **error);

#endif /* __SUPER_FILES_WRITEBACK_PACER_H__ */
