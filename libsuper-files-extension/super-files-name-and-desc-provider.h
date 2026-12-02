/*
 *  super-files-name-and-desc-provider.h - Interface for Super Files extensions that
 *  returns the extension's proper name and description for the plugin
 *  manager only - it is not necessary for extension functionality.
 *
 */

#ifndef SUPER_FILES_NAME_AND_DESC_PROVIDER_H
#define SUPER_FILES_NAME_AND_DESC_PROVIDER_H

#include <glib-object.h>
#include "super-files-extension-types.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_NAME_AND_DESC_PROVIDER (super_files_name_and_desc_provider_get_type ())

G_DECLARE_INTERFACE (SuperFilesNameAndDescProvider, super_files_name_and_desc_provider,
                     SUPER_FILES, NAME_AND_DESC_PROVIDER,
                     GObject)

typedef SuperFilesNameAndDescProviderInterface SuperFilesNameAndDescProviderIface;

struct _SuperFilesNameAndDescProviderInterface {
    GTypeInterface g_iface;

    GList *(*get_name_and_desc) (SuperFilesNameAndDescProvider *provider);
};

/* Interface Functions */
GList *super_files_name_and_desc_provider_get_name_and_desc (SuperFilesNameAndDescProvider *provider);

G_END_DECLS

#endif
