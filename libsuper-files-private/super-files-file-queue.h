/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*-

   Copyright (C) 2001 Maciej Stachowiak
  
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

   Author: Maciej Stachowiak <mjs@noisehavoc.org>
*/

#ifndef SUPER_FILES_FILE_QUEUE_H
#define SUPER_FILES_FILE_QUEUE_H

#include <libsuper-files-private/super-files-file.h>

typedef struct SuperFilesFileQueue SuperFilesFileQueue;

SuperFilesFileQueue *super_files_file_queue_new      (void);
void               super_files_file_queue_destroy  (SuperFilesFileQueue *queue);

/* Add a file to the tail of the queue, unless it's already in the queue */
void               super_files_file_queue_enqueue  (SuperFilesFileQueue *queue,
						 SuperFilesFile      *file);

/* Return the file at the head of the queue after removing it from the
 * queue. This is dangerous unless you have another ref to the file,
 * since it will unref it.  
 */
SuperFilesFile *     super_files_file_queue_dequeue  (SuperFilesFileQueue *queue);

/* Remove a file from an arbitrary point in the queue in constant time. */
void               super_files_file_queue_remove   (SuperFilesFileQueue *queue,
						 SuperFilesFile      *file);

/* Get the file at the head of the queue without removing or unrefing it. */
SuperFilesFile *     super_files_file_queue_head     (SuperFilesFileQueue *queue);

gboolean           super_files_file_queue_is_empty (SuperFilesFileQueue *queue);

#endif /* SUPER_FILES_FILE_CHANGES_QUEUE_H */
