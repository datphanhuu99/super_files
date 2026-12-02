/*
 *  super-files-info-provider.h - Interface for Super Files extensions that
 *                             provide info about files.
 *
 *  Copyright (C) 2003 Novell, Inc.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 51 Franklin Street, Suite 500, MA 02110-1335, USA.
 * 
 *  Author:  Dave Camp <dave@ximian.com>
 *
 */

/* This interface is implemented by Super Files extensions that want to
 * provide information about files.  Extensions are called when Super Files
 * needs information about a file.  They are passed a SuperFilesFileInfo
 * object which should be filled with relevant information */

#ifndef SUPER_FILES_INFO_PROVIDER_H
#define SUPER_FILES_INFO_PROVIDER_H

#include <glib-object.h>
#include "super-files-extension-types.h"
#include "super-files-file-info.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_INFO_PROVIDER           (super_files_info_provider_get_type ())

G_DECLARE_INTERFACE (SuperFilesInfoProvider, super_files_info_provider,
                     SUPER_FILES, INFO_PROVIDER,
                     GObject)

typedef SuperFilesInfoProviderInterface SuperFilesInfoProviderIface;

typedef void (*SuperFilesInfoProviderUpdateComplete) (SuperFilesInfoProvider    *provider,
						    SuperFilesOperationHandle *handle,
						    SuperFilesOperationResult  result,
						    gpointer                 user_data);

struct _SuperFilesInfoProviderInterface {
	GTypeInterface g_iface;

	SuperFilesOperationResult (*update_file_info) (SuperFilesInfoProvider     *provider,
						     SuperFilesFileInfo         *file,
						     GClosure                 *update_complete,
						     SuperFilesOperationHandle **handle);
	void                    (*cancel_update)    (SuperFilesInfoProvider     *provider,
						     SuperFilesOperationHandle  *handle);
};

/* pre-G_DECLARE_INTERFACE/G_DEFINE_INTERFACE compatibility */
#define SuperFilesInfoProviderIface SuperFilesInfoProviderInterface

/* Interface Functions */
SuperFilesOperationResult super_files_info_provider_update_file_info       (SuperFilesInfoProvider     *provider,
								       SuperFilesFileInfo         *file,
								       GClosure                 *update_complete,
								       SuperFilesOperationHandle **handle);
void                    super_files_info_provider_cancel_update          (SuperFilesInfoProvider     *provider,
								       SuperFilesOperationHandle  *handle);

/* Helper functions for implementations */
void                    super_files_info_provider_update_complete_invoke (GClosure                 *update_complete,
								       SuperFilesInfoProvider     *provider,
								       SuperFilesOperationHandle  *handle,
								       SuperFilesOperationResult   result);

G_END_DECLS

#endif
