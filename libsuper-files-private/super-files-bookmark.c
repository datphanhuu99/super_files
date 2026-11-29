/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */

/* super-files-bookmark.c - implementation of individual bookmarks.
 *
 * Copyright (C) 1999, 2000 Eazel, Inc.
 * Copyright (C) 2011, Red Hat, Inc.
 *
 * The Gnome Library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * The Gnome Library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with the Gnome Library; see the file COPYING.LIB.  If not,
 * write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Authors: John Sullivan <sullivan@eazel.com>
 *          Cosimo Cecchi <cosimoc@redhat.com>
 */

#include <config.h>

#include "super-files-bookmark.h"
#include "super-files-metadata.h"

#include <eel/eel-vfs-extensions.h>
#include <gio/gio.h>
#include <glib/gi18n.h>
#include <gtk/gtk.h>

#include <libsuper-files-private/super-files-file.h>
#include <libsuper-files-private/super-files-file-utilities.h>
#include <libsuper-files-private/super-files-icon-names.h>

#define DEBUG_FLAG SUPER_FILES_DEBUG_BOOKMARKS
#include <libsuper-files-private/super-files-debug.h>

enum {
	CONTENTS_CHANGED,
    LOOKUP_METADATA,
	LAST_SIGNAL
};

enum {
	PROP_NAME = 1,
	PROP_CUSTOM_NAME,
	PROP_LOCATION,
	PROP_ICON_NAME,
    PROP_METADATA,
	NUM_PROPERTIES
};

#define ELLIPSISED_MENU_ITEM_MIN_CHARS  32

static GParamSpec* properties[NUM_PROPERTIES] = { NULL };
static guint signals[LAST_SIGNAL] = { 0 };

typedef enum {
    EXISTS_UNKNOWN,
    EXISTS_YES,
    EXISTS_NO
} ExistsState;

/* An existence query in flight, with the bookmarks waiting on its answer
 * (unowned, they remove themselves at finalize). */
typedef struct {
    GList *bookmarks;
} ExistsQuery;

struct SuperFilesBookmarkDetails
{
	char *name;
	gboolean has_custom_name;
	GFile *location;
    gchar *icon_name;
	SuperFilesFile *file;

	char *scroll_file;

    SuperFilesBookmarkMetadata *metadata;

    ExistsState exists;
    ExistsQuery *exists_query;
};

/* Location -> ExistsQuery */
static GHashTable *exists_queries = NULL;

static void	  super_files_bookmark_disconnect_file	  (SuperFilesBookmark	 *file);
static void   super_files_bookmark_connect_file      (SuperFilesBookmark  *bookmark);
static void   super_files_bookmark_set_exists        (SuperFilesBookmark  *bookmark,
                                               ExistsState    state);
static void   query_exists                    (SuperFilesBookmark  *bookmark);

G_DEFINE_TYPE (SuperFilesBookmark, super_files_bookmark, G_TYPE_OBJECT);

static void
super_files_bookmark_set_name_internal (SuperFilesBookmark *bookmark,
				     const char *new_name)
{
	if (g_strcmp0 (bookmark->details->name, new_name) != 0) {
		g_free (bookmark->details->name);
		bookmark->details->name = g_strdup (new_name);

		g_object_notify_by_pspec (G_OBJECT (bookmark), properties[PROP_NAME]);
	}
}

static void
super_files_bookmark_update_icon (SuperFilesBookmark *bookmark)
{
    gchar *new_icon_name;

    if (bookmark->details->file == NULL) {
        return;
    }

    if (!super_files_file_is_not_yet_confirmed (bookmark->details->file) &&
        super_files_file_check_if_ready (bookmark->details->file,
                                  SUPER_FILES_FILE_ATTRIBUTES_FOR_ICON)) {
        DEBUG ("%s: set new icon", super_files_bookmark_get_name (bookmark));

        new_icon_name = super_files_file_get_control_icon_name (bookmark->details->file);
        g_object_set (bookmark,
                      "icon-name", new_icon_name,
                      NULL);

        g_free (new_icon_name);
    }
}

static void
bookmark_set_name_from_ready_file (SuperFilesBookmark *self,
				   SuperFilesFile *file)
{
	gchar *display_name;

	if (self->details->has_custom_name) {
		return;
	}

	display_name = super_files_file_get_display_name (self->details->file);

	if (super_files_file_is_home (self->details->file)) {
		super_files_bookmark_set_custom_name (self, _("Home"));
	} else if (g_strcmp0 (self->details->name, display_name) != 0) {
		super_files_bookmark_set_custom_name (self, display_name);
		DEBUG ("%s: name changed to %s", super_files_bookmark_get_name (self), display_name);
	}

	g_free (display_name);
}

static gchar *
get_default_folder_icon_name (SuperFilesBookmark *bookmark)
{
    gchar *ret = NULL;

    if (g_file_is_native (bookmark->details->location)) {
        ret = g_strdup (SUPER_FILES_ICON_SYMBOLIC_FOLDER);
    } else {
        gchar *uri = g_file_get_uri (bookmark->details->location);
        if (g_str_has_prefix (uri, EEL_SEARCH_URI)) {
            ret = g_strdup (SUPER_FILES_ICON_SYMBOLIC_FOLDER_SAVED_SEARCH);
        } else {
            ret = g_strdup (SUPER_FILES_ICON_SYMBOLIC_FOLDER_REMOTE);
        }
        g_free (uri);
    }

    return ret;
}

static gchar *
construct_default_icon_from_metadata (SuperFilesBookmark *bookmark)
{
    return get_default_folder_icon_name (bookmark);

/* TODO: Remove emblem stuff from bookmarks */
    // if (ret != NULL && md->emblems != NULL) {
    //     guint i = 0;

    //     GIcon *emb_icon;
    //     GEmblem *emblem;

    //     emb_icon = g_themed_icon_new (md->emblems[i]);
    //     emblem = g_emblem_new (emb_icon);

    //     ret = g_emblemed_icon_new (ret, emblem);

    //     i++;

    //     while (i < g_strv_length (md->emblems)) {
    //         emb_icon = g_themed_icon_new (md->emblems[i]);
    //         emblem = g_emblem_new (emb_icon);

    //         g_emblemed_icon_add_emblem (G_EMBLEMED_ICON (ret), emblem);

    //         i++;
    //     }
    // }

    // return ret;
}

static void
super_files_bookmark_set_icon_to_default (SuperFilesBookmark *bookmark)
{
    gchar *icon_name;

    icon_name = construct_default_icon_from_metadata (bookmark);

    if (bookmark->details->exists != EXISTS_YES) {
        DEBUG ("%s: file not known to exist, use special icon", super_files_bookmark_get_name (bookmark));

        g_clear_pointer (&icon_name, g_free);

        icon_name = g_strdup (SUPER_FILES_ICON_SYMBOLIC_MISSING_BOOKMARK);
    }

    DEBUG ("%s: setting icon to default", super_files_bookmark_get_name (bookmark));

    g_object_set (bookmark,
                  "icon-name", icon_name,
                  NULL);

    g_free (icon_name);
}

static gboolean
metadata_changed (SuperFilesBookmark *bookmark)
{
    gboolean ret = FALSE;
    SuperFilesBookmarkMetadata *data = super_files_bookmark_get_updated_metadata (bookmark);
    gboolean has_custom = data && data->emblems;

    gboolean had_custom = bookmark->details->metadata != NULL;

    if ((has_custom && !had_custom) ||
       (had_custom && !has_custom)) {
        ret = TRUE;

    } else if (has_custom && had_custom) {
        SuperFilesBookmarkMetadata *md = bookmark->details->metadata;
        ret = super_files_bookmark_metadata_compare (data, md);
    }

    super_files_bookmark_metadata_free (data);

    return ret;
}

static void
bookmark_file_changed_callback (SuperFilesFile *file,
				SuperFilesBookmark *bookmark)
{
	GFile *location;

	g_assert (file == bookmark->details->file);

	DEBUG ("%s: file changed", super_files_bookmark_get_name (bookmark));

	location = super_files_file_get_location (file);

	if (!g_file_equal (bookmark->details->location, location) &&
	    !super_files_file_is_in_trash (file)) {
		DEBUG ("%s: file got moved", super_files_bookmark_get_name (bookmark));

		g_object_unref (bookmark->details->location);
		bookmark->details->location = g_object_ref (location);

		g_object_notify_by_pspec (G_OBJECT (bookmark), properties[PROP_LOCATION]);
		g_signal_emit (bookmark, signals[CONTENTS_CHANGED], 0);
	}

	g_object_unref (location);

	if (super_files_file_is_gone (file) ||
	    super_files_file_is_in_trash (file)) {
        /* Trashed, deleted, or moved without us noticing. connect_file
         * re-checks the location the next time the bookmark is used. */
		DEBUG ("%s: trashed", super_files_bookmark_get_name (bookmark));
        super_files_bookmark_set_exists (bookmark, EXISTS_NO);
	} else {
		super_files_bookmark_update_icon (bookmark);
		bookmark_set_name_from_ready_file (bookmark, file);

        if (metadata_changed (bookmark)) {
            g_signal_emit (bookmark, signals[CONTENTS_CHANGED], 0);
        }
	}
}

static void
super_files_bookmark_disconnect_file (SuperFilesBookmark *bookmark)
{
	if (bookmark->details->file != NULL) {
		DEBUG ("%s: disconnecting file",
		       super_files_bookmark_get_name (bookmark));

        g_signal_handlers_disconnect_by_func (bookmark->details->file,
                                              G_CALLBACK (bookmark_file_changed_callback),
                                              bookmark);

		g_clear_object (&bookmark->details->file);
	}
}

static void
super_files_bookmark_connect_file (SuperFilesBookmark *bookmark)
{
	if (bookmark->details->file != NULL) {
		DEBUG ("%s: file already connected, returning",
		       super_files_bookmark_get_name (bookmark));
		return;
	}

    if (bookmark->details->exists == EXISTS_YES) {
        DEBUG ("%s: creating file", super_files_bookmark_get_name (bookmark));

		bookmark->details->file = super_files_file_get (bookmark->details->location);

        g_assert (!super_files_file_is_gone (bookmark->details->file));

        g_signal_connect_object (bookmark->details->file, "changed",
                                 G_CALLBACK (bookmark_file_changed_callback),
                                 bookmark, 0);
    } else {
        query_exists (bookmark);
	}

	/* Set icon based on available information. */
	super_files_bookmark_update_icon (bookmark);

	if (bookmark->details->icon_name == NULL) {
		super_files_bookmark_set_icon_to_default (bookmark);
	}

	if (bookmark->details->file != NULL &&
	    super_files_file_check_if_ready (bookmark->details->file, SUPER_FILES_FILE_ATTRIBUTE_INFO)) {
		bookmark_set_name_from_ready_file (bookmark, bookmark->details->file);
	}

	if (bookmark->details->name == NULL) {
		bookmark->details->name = super_files_compute_title_for_location (bookmark->details->location);
	}
}

static void
super_files_bookmark_set_exists (SuperFilesBookmark *bookmark,
                          ExistsState   state)
{
    if (bookmark->details->exists == state) {
        return;
    }

    DEBUG ("%s: exists state %d -> %d", super_files_bookmark_get_name (bookmark),
           bookmark->details->exists, state);

    bookmark->details->exists = state;

    if (state == EXISTS_YES) {
        super_files_bookmark_set_icon_to_default (bookmark);
        super_files_bookmark_connect_file (bookmark);
    } else {
        super_files_bookmark_disconnect_file (bookmark);
        super_files_bookmark_set_icon_to_default (bookmark);
    }
}

static void
exists_query_cb (GObject      *source,
                 GAsyncResult *res,
                 gpointer      user_data)
{
    GFile *location = G_FILE (source);
    g_autoptr(GError) error = NULL;
    ExistsState state = EXISTS_NO;
    ExistsQuery *query;
    GFileInfo *info;
    GList *l;

    info = g_file_query_info_finish (location, res, &error);

    /* A broken symlink, or a stat refused with EACCES, still returns an info
     * but not a location that can be opened. */
    if (info != NULL &&
        g_file_info_has_attribute (info, G_FILE_ATTRIBUTE_STANDARD_TYPE) &&
        g_file_info_get_file_type (info) != G_FILE_TYPE_SYMBOLIC_LINK) {
        state = EXISTS_YES;
    } else {
        g_autofree gchar *uri = g_file_get_uri (location);

        DEBUG ("%s: not usable: %s", uri, error != NULL ? error->message : "no file type");
    }

    g_clear_object (&info);

    query = g_hash_table_lookup (exists_queries, location);
    g_hash_table_remove (exists_queries, location);

    g_list_foreach (query->bookmarks, (GFunc) g_object_ref, NULL);

    for (l = query->bookmarks; l != NULL; l = l->next) {
        SuperFilesBookmark *bookmark = SUPER_FILES_BOOKMARK (l->data);

        bookmark->details->exists_query = NULL;

        /* The bookmark followed its folder to a new location meanwhile. */
        if (!g_file_equal (bookmark->details->location, location)) {
            query_exists (bookmark);
            continue;
        }

        super_files_bookmark_set_exists (bookmark, state);
    }

    g_list_free_full (query->bookmarks, g_object_unref);
    g_free (query);
}

/* Only one query per location is in flight: a stat stuck on a dead mount
 * can't be cancelled, so later checks join it rather than parking another
 * worker thread. Paths under an untriggered automount are answered from the
 * mount table so the query never mounts them. */
static void
query_exists (SuperFilesBookmark *bookmark)
{
    g_autofree gchar *path = NULL;
    ExistsQuery *query;

    if (bookmark->details->exists_query != NULL) {
        return;
    }

    path = g_file_get_path (bookmark->details->location);

    if (path != NULL && super_files_path_is_under_untriggered_automount (path)) {
        super_files_bookmark_set_exists (bookmark, EXISTS_NO);
        return;
    }

    if (exists_queries == NULL) {
        exists_queries = g_hash_table_new_full (g_file_hash, (GEqualFunc) g_file_equal,
                                                g_object_unref, NULL);
    }

    query = g_hash_table_lookup (exists_queries, bookmark->details->location);

    if (query == NULL) {
        query = g_new0 (ExistsQuery, 1);
        g_hash_table_insert (exists_queries, g_object_ref (bookmark->details->location), query);

        g_file_query_info_async (bookmark->details->location,
                                 G_FILE_ATTRIBUTE_STANDARD_TYPE,
                                 G_FILE_QUERY_INFO_NONE,
                                 G_PRIORITY_DEFAULT,
                                 NULL,
                                 exists_query_cb,
                                 NULL);
    }

    query->bookmarks = g_list_prepend (query->bookmarks, bookmark);
    bookmark->details->exists_query = query;
}

void
super_files_bookmark_update_exists (SuperFilesBookmark *bookmark)
{
    query_exists (bookmark);
}

/* Lets a bookmark replacing @previous (same location, from a reloaded list)
 * start out with its known state, and join any query @previous is waiting on.
 * connect_file won't start one for a bookmark already known to exist. */
void
super_files_bookmark_inherit_exists (SuperFilesBookmark *bookmark,
                              SuperFilesBookmark *previous)
{
    bookmark->details->exists = previous->details->exists;

    if (previous->details->exists_query != NULL) {
        query_exists (bookmark);
    }
}

/* GObject methods */

static void
super_files_bookmark_set_property (GObject *object,
				guint property_id,
				const GValue *value,
				GParamSpec *pspec)
{
	SuperFilesBookmark *self = SUPER_FILES_BOOKMARK (object);
	switch (property_id) {
	case PROP_ICON_NAME:
        ;
        const gchar *new_icon_name;

        new_icon_name = g_value_get_string (value);
        if (new_icon_name != NULL && g_strcmp0 (self->details->icon_name, new_icon_name) != 0) {
            g_clear_pointer (&self->details->icon_name, g_free);
            self->details->icon_name = g_strdup (new_icon_name);
            g_object_notify_by_pspec (object, pspec);
        }
		break;
	case PROP_LOCATION:
		self->details->location = g_value_dup_object (value);
		break;
	case PROP_CUSTOM_NAME:
		self->details->has_custom_name = g_value_get_boolean (value);
		break;
	case PROP_NAME:
		super_files_bookmark_set_name_internal (self, g_value_get_string (value));
		break;
    case PROP_METADATA:
        if (self->details->metadata)
            g_clear_pointer (&self->details->metadata, super_files_bookmark_metadata_free);

        self->details->metadata = g_value_get_pointer (value);
        break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (object, property_id, pspec);
		break;
	}
}

static void
super_files_bookmark_get_property (GObject *object,
				guint property_id,
				GValue *value,
				GParamSpec *pspec)
{
	SuperFilesBookmark *self = SUPER_FILES_BOOKMARK (object);

	switch (property_id) {
	case PROP_NAME:
		g_value_set_string (value, self->details->name);
		break;
	case PROP_ICON_NAME:
		g_value_set_string (value, self->details->icon_name);
		break;
	case PROP_LOCATION:
		g_value_set_object (value, self->details->location);
		break;
	case PROP_CUSTOM_NAME:
		g_value_set_boolean (value, self->details->has_custom_name);
		break;
    case PROP_METADATA:
        g_value_set_pointer (value, self->details->metadata);
        break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (object, property_id, pspec);
		break;
	}
}

static void
super_files_bookmark_finalize (GObject *object)
{
	SuperFilesBookmark *bookmark;
    ExistsQuery *query;

	g_assert (SUPER_FILES_IS_BOOKMARK (object));

	bookmark = SUPER_FILES_BOOKMARK (object);

	super_files_bookmark_disconnect_file (bookmark);

    query = bookmark->details->exists_query;

    if (query != NULL) {
        query->bookmarks = g_list_remove (query->bookmarks, bookmark);
    }

	g_object_unref (bookmark->details->location);
	g_clear_pointer (&bookmark->details->icon_name, g_free);

    g_clear_pointer (&bookmark->details->metadata, super_files_bookmark_metadata_free);

	g_free (bookmark->details->name);
	g_free (bookmark->details->scroll_file);

	G_OBJECT_CLASS (super_files_bookmark_parent_class)->finalize (object);
}

static void
super_files_bookmark_class_init (SuperFilesBookmarkClass *class)
{
	GObjectClass *oclass = G_OBJECT_CLASS (class);

	oclass->finalize = super_files_bookmark_finalize;
	oclass->get_property = super_files_bookmark_get_property;
	oclass->set_property = super_files_bookmark_set_property;

	signals[CONTENTS_CHANGED] =
		g_signal_new ("contents-changed",
		              G_TYPE_FROM_CLASS (class),
		              G_SIGNAL_RUN_LAST,
		              G_STRUCT_OFFSET (SuperFilesBookmarkClass, contents_changed),
		              NULL, NULL,
		              g_cclosure_marshal_VOID__VOID,
		              G_TYPE_NONE, 0);

	properties[PROP_NAME] =
		g_param_spec_string ("name",
				     "Bookmark's name",
				     "The name of this bookmark",
				     NULL,
				     G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_CONSTRUCT);

	properties[PROP_CUSTOM_NAME] =
		g_param_spec_boolean ("custom-name",
				      "Whether the bookmark has a custom name",
				      "Whether the bookmark has a custom name",
				      FALSE,
				      G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_CONSTRUCT);

	properties[PROP_LOCATION] =
		g_param_spec_object ("location",
				     "Bookmark's location",
				     "The location of this bookmark",
				     G_TYPE_FILE,
				     G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_CONSTRUCT_ONLY);

	properties[PROP_ICON_NAME] =
		g_param_spec_string ("icon-name",
				     "Bookmark's icon name",
				     "The icon name for this bookmark",
				     NULL,
				     G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

    properties[PROP_METADATA] =
        g_param_spec_pointer ("metadata",
                     "Bookmark's non-gvfs metadata",
                     "Metadata for defining the bookmark's icon",
                     G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS);

	g_object_class_install_properties (oclass, NUM_PROPERTIES, properties);

	g_type_class_add_private (class, sizeof (SuperFilesBookmarkDetails));
}

static void
super_files_bookmark_init (SuperFilesBookmark *bookmark)
{
	bookmark->details = G_TYPE_INSTANCE_GET_PRIVATE (bookmark, SUPER_FILES_TYPE_BOOKMARK,
							 SuperFilesBookmarkDetails);
}

const gchar *
super_files_bookmark_get_name (SuperFilesBookmark *bookmark)
{
	g_return_val_if_fail (SUPER_FILES_IS_BOOKMARK (bookmark), NULL);

	return bookmark->details->name;
}

gboolean
super_files_bookmark_get_has_custom_name (SuperFilesBookmark *bookmark)
{
	g_return_val_if_fail(SUPER_FILES_IS_BOOKMARK (bookmark), FALSE);

	return (bookmark->details->has_custom_name);
}

/**
 * super_files_bookmark_set_custom_name:
 *
 * Change the user-displayed name of a bookmark.
 * @new_name: The new user-displayed name for this bookmark, mustn't be NULL.
 *
 **/
void
super_files_bookmark_set_custom_name (SuperFilesBookmark *bookmark,
				   const char *new_name)
{
	g_return_if_fail (new_name != NULL);
	g_return_if_fail (SUPER_FILES_IS_BOOKMARK (bookmark));

	g_object_set (bookmark,
		      "custom-name", TRUE,
		      "name", new_name,
		      NULL);

	g_signal_emit (bookmark, signals[CONTENTS_CHANGED], 0);
}

/**
 * super_files_bookmark_compare_with:
 *
 * Check whether two bookmarks are considered identical.
 * @a: first SuperFilesBookmark*.
 * @b: second SuperFilesBookmark*.
 *
 * Return value: 0 if @a and @b have same name and uri, 1 otherwise
 * (GCompareFunc style)
 **/
int
super_files_bookmark_compare_with (gconstpointer a, gconstpointer b)
{
	SuperFilesBookmark *bookmark_a;
	SuperFilesBookmark *bookmark_b;

	g_return_val_if_fail (SUPER_FILES_IS_BOOKMARK (a), 1);
	g_return_val_if_fail (SUPER_FILES_IS_BOOKMARK (b), 1);

	bookmark_a = SUPER_FILES_BOOKMARK (a);
	bookmark_b = SUPER_FILES_BOOKMARK (b);

	if (!g_file_equal (bookmark_a->details->location,
			   bookmark_b->details->location)) {
		return 1;
	}

	if (g_strcmp0 (bookmark_a->details->name,
		       bookmark_b->details->name) != 0) {
		return 1;
	}

	return 0;
}

/**
 * super_files_bookmark_compare_uris:
 *
 * Check whether the uris of two bookmarks are for the same location.
 * @a: first SuperFilesBookmark*.
 * @b: second SuperFilesBookmark*.
 *
 * Return value: 0 if @a and @b have matching uri, 1 otherwise
 * (GCompareFunc style)
 **/
int
super_files_bookmark_compare_uris (gconstpointer a, gconstpointer b)
{
	SuperFilesBookmark *bookmark_a;
	SuperFilesBookmark *bookmark_b;

	g_return_val_if_fail (SUPER_FILES_IS_BOOKMARK (a), 1);
	g_return_val_if_fail (SUPER_FILES_IS_BOOKMARK (b), 1);

	bookmark_a = SUPER_FILES_BOOKMARK (a);
	bookmark_b = SUPER_FILES_BOOKMARK (b);

	return !g_file_equal (bookmark_a->details->location,
			      bookmark_b->details->location);
}

SuperFilesBookmark *
super_files_bookmark_copy (SuperFilesBookmark *bookmark)
{
	g_return_val_if_fail (SUPER_FILES_IS_BOOKMARK (bookmark), NULL);

    return super_files_bookmark_new (bookmark->details->location,
                              bookmark->details->has_custom_name ?
                                  bookmark->details->name : NULL,
                              bookmark->details->icon_name,
                              bookmark->details->metadata ?
                                  super_files_bookmark_metadata_copy (bookmark->details->metadata) : NULL);
}

gchar *
super_files_bookmark_get_icon_name (SuperFilesBookmark *bookmark)
{
	g_return_val_if_fail (SUPER_FILES_IS_BOOKMARK (bookmark), NULL);

	/* Try to connect a file in case file exists now but didn't earlier. */
	super_files_bookmark_connect_file (bookmark);

	if (bookmark->details->icon_name) {
		return g_strdup (bookmark->details->icon_name);
	}
	return NULL;
}

GFile *
super_files_bookmark_get_location (SuperFilesBookmark *bookmark)
{
	g_return_val_if_fail(SUPER_FILES_IS_BOOKMARK (bookmark), NULL);

	/* Try to connect a file in case file exists now but didn't earlier.
	 * This allows a bookmark to update its image properly in the case
	 * where a new file appears with the same URI as a previously-deleted
	 * file. Calling connect_file here means that attempts to activate the
	 * bookmark will update its image if possible.
	 */
	super_files_bookmark_connect_file (bookmark);

	return g_object_ref (bookmark->details->location);
}

char *
super_files_bookmark_get_uri (SuperFilesBookmark *bookmark)
{
    /* Called from the bookmark list's save thread, so no connect_file here. */
    return g_file_get_uri (bookmark->details->location);
}

SuperFilesBookmark *
super_files_bookmark_new (GFile                *location,
                   const gchar          *custom_name,
                   const gchar          *icon_name,
                   SuperFilesBookmarkMetadata *md)
{
	SuperFilesBookmark *new_bookmark;
    gchar *name;

    if (custom_name == NULL)
        name = g_file_get_basename (location);
    else
        name = g_strdup (custom_name);

    new_bookmark = SUPER_FILES_BOOKMARK (g_object_new (SUPER_FILES_TYPE_BOOKMARK,
						"location", location,
						"icon-name", icon_name,
						"name", name,
						"custom-name", custom_name != NULL,
						"metadata", md,
						NULL));
    g_free (name);

    return new_bookmark;
}

static GtkWidget *
create_image_widget_for_bookmark (SuperFilesBookmark *bookmark)
{
    GtkWidget *widget;
    gchar *icon_name;

    icon_name = super_files_bookmark_get_icon_name (bookmark);

    widget = gtk_image_new_from_icon_name (icon_name, GTK_ICON_SIZE_MENU);

    g_free (icon_name);

	return widget;
}

/**
 * super_files_bookmark_menu_item_new:
 *
 * Return a menu item representing a bookmark.
 * @bookmark: The bookmark the menu item represents.
 * Return value: A newly-created bookmark, not yet shown.
 **/
GtkWidget *
super_files_bookmark_menu_item_new (SuperFilesBookmark *bookmark)
{
	GtkWidget *menu_item;
	GtkWidget *image_widget;
	GtkLabel *label;
	const char *name;

	name = super_files_bookmark_get_name (bookmark);
	menu_item = gtk_image_menu_item_new_with_label (name);
	label = GTK_LABEL (gtk_bin_get_child (GTK_BIN (menu_item)));
	gtk_label_set_use_underline (label, FALSE);
	gtk_label_set_ellipsize (label, PANGO_ELLIPSIZE_END);
	gtk_label_set_max_width_chars (label, ELLIPSISED_MENU_ITEM_MIN_CHARS);

	image_widget = create_image_widget_for_bookmark (bookmark);
	if (image_widget != NULL) {
		gtk_widget_show (image_widget);
		gtk_image_menu_item_set_image (GTK_IMAGE_MENU_ITEM (menu_item),
					       image_widget);
	}

	return menu_item;
}

/* FALSE until a query has confirmed the location exists. */
gboolean
super_files_bookmark_uri_get_exists (SuperFilesBookmark *bookmark)
{
    return bookmark->details->exists == EXISTS_YES;
}

void
super_files_bookmark_set_scroll_pos (SuperFilesBookmark      *bookmark,
				  const char            *uri)
{
	g_free (bookmark->details->scroll_file);
	bookmark->details->scroll_file = g_strdup (uri);
}

char *
super_files_bookmark_get_scroll_pos (SuperFilesBookmark      *bookmark)
{
	return g_strdup (bookmark->details->scroll_file);
}

void
super_files_bookmark_connect (SuperFilesBookmark *bookmark)
{
    super_files_bookmark_connect_file (bookmark);
}

static gchar **
char_list_to_strv (GList *list)
{
    GList *iter;

    GPtrArray *array = g_ptr_array_new ();

    for (iter = list; iter != NULL; iter = iter->next) {
        g_ptr_array_add (array, g_strdup (iter->data));
    }

    g_ptr_array_add (array, NULL);

    return (char **) g_ptr_array_free (array, FALSE);
}

SuperFilesBookmarkMetadata *
super_files_bookmark_get_updated_metadata (SuperFilesBookmark  *bookmark)
{
    SuperFilesBookmarkMetadata *ret = NULL;

    if (!bookmark->details->file)
        return NULL;

    if (bookmark->details->file && !super_files_file_is_gone (bookmark->details->file)) {
        GList *custom_emblems = NULL;

        custom_emblems = super_files_file_get_metadata_list (bookmark->details->file, SUPER_FILES_METADATA_KEY_EMBLEMS);

        if (custom_emblems) {
            ret = super_files_bookmark_metadata_new ();
            ret->emblems = char_list_to_strv (custom_emblems);

            g_list_free_full (custom_emblems, g_free);
        }

    } else if (bookmark->details->metadata) {
        ret = super_files_bookmark_metadata_copy (bookmark->details->metadata);
    }

    return ret;
}

SuperFilesBookmarkMetadata *
super_files_bookmark_get_current_metadata (SuperFilesBookmark *bookmark)
{
    if (bookmark->details->metadata)
        return bookmark->details->metadata;

    return NULL;
}

SuperFilesBookmarkMetadata *
super_files_bookmark_metadata_new (void)
{
    SuperFilesBookmarkMetadata *meta = g_new0 (SuperFilesBookmarkMetadata, 1);

    return meta;
}

SuperFilesBookmarkMetadata *
super_files_bookmark_metadata_copy (SuperFilesBookmarkMetadata *meta)
{
    SuperFilesBookmarkMetadata *copy = super_files_bookmark_metadata_new ();

    copy->bookmark_name = g_strdup (meta->bookmark_name);
    copy->emblems = g_strdupv (meta->emblems);

    return copy;
}

gboolean
super_files_bookmark_metadata_compare (SuperFilesBookmarkMetadata *d1,
                                SuperFilesBookmarkMetadata *d2)
{
    if (g_strcmp0 (d1->bookmark_name, d2->bookmark_name) != 0 ||
        (g_strv_length (d1->emblems) != g_strv_length (d2->emblems)))
        return FALSE;

    guint i;

    for (i = 0; i < g_strv_length (d1->emblems); i++) {
        if (g_strcmp0 (d1->emblems[i], d2->emblems[i]) != 0)
            return FALSE;
    }

    return TRUE;
}

void
super_files_bookmark_metadata_free (SuperFilesBookmarkMetadata *metadata)
{
    if (metadata == NULL) {
        return;
    }

    g_free (metadata->bookmark_name);
    g_strfreev (metadata->emblems);

    g_free (metadata);
}
