/* super-files-action-config-widget.h */

/*  A widget that displays a list of actions to enable or disable.
 *  This is usually part of a SuperFilesPluginManagerWidget
 */

#ifndef __SUPER_FILES_ACTION_CONFIG_WIDGET_H__
#define __SUPER_FILES_ACTION_CONFIG_WIDGET_H__

#include <glib-object.h>
#include <gtk/gtk.h>
#include <glib/gi18n.h>

#include "super-files-config-base-widget.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_ACTION_CONFIG_WIDGET (super_files_action_config_widget_get_type())

#define SUPER_FILES_ACTION_CONFIG_WIDGET(obj) (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_ACTION_CONFIG_WIDGET, SuperFilesActionConfigWidget))
#define SUPER_FILES_ACTION_CONFIG_WIDGET_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_ACTION_CONFIG_WIDGET, SuperFilesActionConfigWidgetClass))
#define SUPER_FILES_IS_ACTION_CONFIG_WIDGET(obj) (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_ACTION_CONFIG_WIDGET))
#define SUPER_FILES_IS_ACTION_CONFIG_WIDGET_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_ACTION_CONFIG_WIDGET))
#define SUPER_FILES_ACTION_CONFIG_WIDGET_GET_CLASS(obj) (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_ACTION_CONFIG_WIDGET, SuperFilesActionConfigWidgetClass))

typedef struct _SuperFilesActionConfigWidget SuperFilesActionConfigWidget;
typedef struct _SuperFilesActionConfigWidgetClass SuperFilesActionConfigWidgetClass;

struct _SuperFilesActionConfigWidget
{
  SuperFilesConfigBaseWidget parent;

  GList *actions;

  GList *dir_monitors;
  gulong bl_handler;
};

struct _SuperFilesActionConfigWidgetClass
{
  SuperFilesConfigBaseWidgetClass parent_class;
};

GType super_files_action_config_widget_get_type (void);

GtkWidget  *super_files_action_config_widget_new                   (void);

G_END_DECLS

#endif /* __SUPER_FILES_ACTION_CONFIG_WIDGET_H__ */
