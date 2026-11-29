/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * Super Files
 *
 * Copyright (C) 2011 Red Hat, Inc.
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
 * Author: Cosimo Cecchi <cosimoc@redhat.com>
 */

#ifndef __SUPER_FILES_PROGRESS_INFO_MANAGER_H__
#define __SUPER_FILES_PROGRESS_INFO_MANAGER_H__

#include <glib-object.h>

#include <libsuper-files-private/super-files-progress-info.h>

#define SUPER_FILES_TYPE_PROGRESS_INFO_MANAGER super_files_progress_info_manager_get_type()
#define SUPER_FILES_PROGRESS_INFO_MANAGER(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_PROGRESS_INFO_MANAGER, SuperFilesProgressInfoManager))
#define SUPER_FILES_PROGRESS_INFO_MANAGER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_PROGRESS_INFO_MANAGER, SuperFilesProgressInfoManagerClass))
#define SUPER_FILES_IS_PROGRESS_INFO_MANAGER(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_PROGRESS_INFO_MANAGER))
#define SUPER_FILES_IS_PROGRESS_INFO_MANAGER_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_PROGRESS_INFO_MANAGER))
#define SUPER_FILES_PROGRESS_INFO_MANAGER_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_PROGRESS_INFO_MANAGER, SuperFilesProgressInfoManagerClass))

typedef struct _SuperFilesProgressInfoManager SuperFilesProgressInfoManager;
typedef struct _SuperFilesProgressInfoManagerClass SuperFilesProgressInfoManagerClass;
typedef struct _SuperFilesProgressInfoManagerPriv SuperFilesProgressInfoManagerPriv;

struct _SuperFilesProgressInfoManager {
  GObject parent;

  /* private */
  SuperFilesProgressInfoManagerPriv *priv;
};

struct _SuperFilesProgressInfoManagerClass {
  GObjectClass parent_class;
};

GType super_files_progress_info_manager_get_type (void);

SuperFilesProgressInfoManager* super_files_progress_info_manager_new (void);

void super_files_progress_info_manager_add_new_info (SuperFilesProgressInfoManager *self,
                                                  SuperFilesProgressInfo *info);
GList *super_files_progress_info_manager_get_all_infos (SuperFilesProgressInfoManager *self);

G_END_DECLS

#endif /* __SUPER_FILES_PROGRESS_INFO_MANAGER_H__ */
