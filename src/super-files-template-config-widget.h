/* super-files-script-config-widget.h */

/*  A widget that displays a list of scripts to enable or disable.
 *  This is usually part of a SuperFilesPluginManagerWidget
 */

#ifndef __SUPER_FILES_TEMPLATE_CONFIG_WIDGET_H__
#define __SUPER_FILES_TEMPLATE_CONFIG_WIDGET_H__

#include <glib-object.h>
#include <gtk/gtk.h>
#include <glib/gi18n.h>

#include "super-files-config-base-widget.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_TEMPLATE_CONFIG_WIDGET (super_files_template_config_widget_get_type())

#define SUPER_FILES_TEMPLATE_CONFIG_WIDGET(obj) (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_TEMPLATE_CONFIG_WIDGET, SuperFilesTemplateConfigWidget))
#define SUPER_FILES_TEMPLATE_CONFIG_WIDGET_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_TEMPLATE_CONFIG_WIDGET, SuperFilesTemplateConfigWidgetClass))
#define SUPER_FILES_IS_TEMPLATE_CONFIG_WIDGET(obj) (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_TEMPLATE_CONFIG_WIDGET))
#define SUPER_FILES_IS_TEMPLATE_CONFIG_WIDGET_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_TEMPLATE_CONFIG_WIDGET))
#define SUPER_FILES_TEMPLATE_CONFIG_WIDGET_GET_CLASS(obj) (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_TEMPLATE_CONFIG_WIDGET, SuperFilesTemplateConfigWidgetClass))

typedef struct _SuperFilesTemplateConfigWidget SuperFilesTemplateConfigWidget;
typedef struct _SuperFilesTemplateConfigWidgetClass SuperFilesTemplateConfigWidgetClass;

struct _SuperFilesTemplateConfigWidget
{
  SuperFilesConfigBaseWidget parent;

  GList *templates;

  GList *dir_monitors;
  GtkWidget *remove_button;
  GtkWidget *rename_button;
  GtkWidget *edit_button;
};

struct _SuperFilesTemplateConfigWidgetClass
{
  SuperFilesConfigBaseWidgetClass parent_class;
};

GType super_files_template_config_widget_get_type (void);

GtkWidget  *super_files_template_config_widget_new                   (void);

G_END_DECLS

#endif /* __SUPER_FILES_TEMPLATE_CONFIG_WIDGET_H__ */
