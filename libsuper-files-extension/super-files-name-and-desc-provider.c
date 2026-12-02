/*
 *  super-files-name-and-desc-provider.c - Interface for Super Files extensions that
 *  returns the extension's proper name and description for the plugin
 *  manager only - it is not necessary for extension functionality.
 *
 */

#include <config.h>
#include "super-files-name-and-desc-provider.h"

#include <glib-object.h>

static void
super_files_name_and_desc_provider_default_init (SuperFilesNameAndDescProviderInterface *klass)
{
}

G_DEFINE_INTERFACE (SuperFilesNameAndDescProvider, super_files_name_and_desc_provider, G_TYPE_OBJECT)

/**
 * super_files_name_and_desc_provider_get_name_and_desc:
 * @provider: a #SuperFilesNameAndDescProvider
 *
 * Returns: (element-type gchar) (transfer full): a list of name:::desc
 * strings.  Optionally, the name of a path executable can be appended as a
 * third component of the list ('name:::desc:::foo-bar-preferences')
 */
GList *
super_files_name_and_desc_provider_get_name_and_desc (SuperFilesNameAndDescProvider *provider)
{
	g_return_val_if_fail (SUPER_FILES_IS_NAME_AND_DESC_PROVIDER (provider), NULL);
	g_return_val_if_fail (SUPER_FILES_NAME_AND_DESC_PROVIDER_GET_IFACE (provider)->get_name_and_desc != NULL, NULL);

	return SUPER_FILES_NAME_AND_DESC_PROVIDER_GET_IFACE (provider)->get_name_and_desc (provider);
}

