/* super-files-config-base-widget.h */

/*  A base widget class for extension/action/script config widgets.
 *  This is usually part of a SuperFilesPluginManagerWidget
 */

#ifndef __SUPER_FILES_CONFIG_BASE_WIDGET_H__
#define __SUPER_FILES_CONFIG_BASE_WIDGET_H__

#include <glib-object.h>
#include <gtk/gtk.h>
#include <glib/gi18n.h>

#include "super-files-window-private.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_CONFIG_BASE_WIDGET (super_files_config_base_widget_get_type())

#define SUPER_FILES_CONFIG_BASE_WIDGET(obj) (G_TYPE_CHECK_INSTANCE_CAST ((obj), SUPER_FILES_TYPE_CONFIG_BASE_WIDGET, SuperFilesConfigBaseWidget))
#define SUPER_FILES_CONFIG_BASE_WIDGET_CLASS(klass) (G_TYPE_CHECK_CLASS_CAST ((klass), SUPER_FILES_TYPE_CONFIG_BASE_WIDGET, SuperFilesConfigBaseWidgetClass))
#define SUPER_FILES_IS_CONFIG_BASE_WIDGET(obj) (G_TYPE_CHECK_INSTANCE_TYPE ((obj), SUPER_FILES_TYPE_CONFIG_BASE_WIDGET))
#define SUPER_FILES_IS_CONFIG_BASE_WIDGET_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), SUPER_FILES_TYPE_CONFIG_BASE_WIDGET))
#define SUPER_FILES_CONFIG_BASE_WIDGET_GET_CLASS(obj) (G_TYPE_INSTANCE_GET_CLASS ((obj), SUPER_FILES_TYPE_CONFIG_BASE_WIDGET, SuperFilesConfigBaseWidgetClass))

typedef struct _SuperFilesConfigBaseWidget SuperFilesConfigBaseWidget;
typedef struct _SuperFilesConfigBaseWidgetClass SuperFilesConfigBaseWidgetClass;

struct _SuperFilesConfigBaseWidget
{
  GtkBin parent;

  GtkWidget *label;
  GtkWidget *listbox;
  GtkWidget *lbuttonbox;
  GtkWidget *rbuttonbox;
  GtkWidget *enable_button;
  GtkWidget *disable_button;
};

struct _SuperFilesConfigBaseWidgetClass
{
  GtkBinClass parent_class;
};

GType super_files_config_base_widget_get_type (void);

GtkWidget *super_files_config_base_widget_get_label          (SuperFilesConfigBaseWidget *widget);
GtkWidget *super_files_config_base_widget_get_listbox        (SuperFilesConfigBaseWidget *widget);
GtkWidget *super_files_config_base_widget_get_enable_button  (SuperFilesConfigBaseWidget *widget);
GtkWidget *super_files_config_base_widget_get_disable_button (SuperFilesConfigBaseWidget *widget);

void       super_files_config_base_widget_set_default_buttons_sensitive (SuperFilesConfigBaseWidget *widget, gboolean sensitive);

void       super_files_config_base_widget_clear_list         (SuperFilesConfigBaseWidget *widget);
SuperFilesWindow *super_files_config_base_widget_get_view_window   (SuperFilesConfigBaseWidget *widget, SuperFilesWindow *view_window);

G_END_DECLS

#endif /* __SUPER_FILES_CONFIG_BASE_WIDGET_H__ */
