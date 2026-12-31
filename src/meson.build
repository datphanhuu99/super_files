dbusBuiltSources = gnome.gdbus_codegen(
  'super-files-freedesktop-generated',
  join_paths(meson.project_source_root(), 'data', 'freedesktop-dbus-interfaces.xml'),
  interface_prefix: 'org.freedesktop.',
  namespace: 'SuperFilesFreedesktop',
  object_manager: true
)

superFilesBuiltSources = gnome.gdbus_codegen(
  'super-files-cinnamon-dbus',
  join_paths(meson.project_source_root(), 'data', 'org.Cinnamon.xml'),
  interface_prefix: 'org.',
  namespace: 'SuperFiles',
  object_manager: true
)

superFilesCommon_sources = [
  dbusBuiltSources,
  superFilesBuiltSources,
  'super-files-action-config-widget.c',
  'super-files-application.c',
  'super-files-blank-desktop-window.c',
  'super-files-bookmark-list.c',
  'super-files-bookmarks-window.c',
  'super-files-config-base-widget.c',
  'super-files-connect-server-dialog-nonmain.c',
  'super-files-connect-server-dialog.c',
  'super-files-connect-server-operation.c',
  'super-files-compress.c',
  'super-files-desktop-icon-grid-view.c',
  'super-files-desktop-item-properties.c',
  'super-files-desktop-manager.c',
  'super-files-desktop-overlay.c',
  'super-files-desktop-window.c',
  'super-files-error-reporting.c',
  'super-files-extension-config-widget.c',
  'super-files-file-management-properties.c',
  'super-files-filter-bar.c',
  'super-files-floating-bar.c',
  'super-files-freedesktop-dbus.c',
  'super-files-icon-view-container.c',
  'super-files-icon-chooser.c',
  'super-files-icon-view-grid-container.c',
  'super-files-icon-view.c',
  'super-files-image-properties-page.c',
  'super-files-interesting-folder-bar.c',
  'super-files-list-model.c',
  'super-files-list-view.c',
  'super-files-location-bar.c',
  'super-files-location-entry.c',
  'super-files-mime-actions.c',
  'super-files-navigation-action.c',
  'super-files-navigation-state.c',
  'super-files-notebook.c',
  'super-files-pathbar.c',
  'super-files-places-sidebar.c',
  'super-files-plugin-manager.c',
  'super-files-previewer.c',
  'super-files-preview-pane.c',
  'super-files-editor-pane.c',
  'super-files-editor-search.c',
  'super-files-editor-multicursor.c',
  'super-files-progress-info-widget.c',
  'super-files-progress-ui-handler.c',
  'super-files-properties-window.c',
  'super-files-query-editor.c',
  'super-files-template-config-widget.c',
  'super-files-self-check-functions.c',
  'super-files-statusbar.c',
  'super-files-thumbnail-problem-bar.c',
  'super-files-toolbar.c',
  'super-files-trash-bar.c',
  'super-files-tree-sidebar-model.c',
  'super-files-tree-sidebar.c',
  'super-files-view-dnd.c',
  'super-files-view-factory.c',
  'super-files-view.c',
  'super-files-window-bookmarks.c',
  'super-files-window-manage-views.c',
  'super-files-window-menus.c',
  'super-files-window-pane.c',
  'super-files-window-slot-dnd.c',
  'super-files-window-slot.c',
  'super-files-window.c',
  'super-files-x-content-bar.c',
]

superFilesWindow_sources = [
  'super-files-main-application.c',
  'super-files-main.c',
]
superFilesWindow_headers = [
  'super-files-main-application.h',
]

superFilesDesktop_sources = [
  'super-files-desktop-application.c',
  'super-files-desktop-icon-view.c',
  'super-files-desktop-main.c',
]
superFilesDesktop_headers = [
  'super-files-desktop-application.h',
  'super-files-desktop-overlay.h',
  'super-files-desktop-icon-view.h',
]


if enableEmptyView
  superFilesCommon_sources += 'super-files-empty-view.c'
endif

super_files_deps = [ cinnamon, gail, glib, gtk, gtksourceview, math,
  egg, super_files_extension, super_files_private, xapp ]

if exempi_enabled
  super_files_deps += exempi
endif

if libexif_enabled
  super_files_deps += libexif
endif

if gtk_layer_shell_enabled
  super_files_deps += gtk_layer_shell
  super_files_deps += wayland_client
endif

super_files = executable('super-files',
  superFilesCommon_sources + superFilesWindow_sources,
  include_directories: [ rootInclude ],
  c_args: super_files_definitions,
  dependencies: super_files_deps,
  install: true
)

superFilesDesktop = executable('super-files-desktop',
  superFilesCommon_sources + superFilesDesktop_sources,
  include_directories: [ rootInclude],
  c_args: super_files_definitions,
  dependencies: super_files_deps,
  install: true
)

super_files_autorun_software = executable('super-files-autorun-software',
  [ 'super-files-autorun-software.c' ],
  include_directories: [ rootInclude, ],
  c_args: super_files_definitions,
  dependencies: super_files_deps,
  install: true
)

super_files_connect_server = executable('super-files-connect-server',
  [
    'super-files-bookmark-list.c',
    'super-files-connect-server-dialog.c',
    'super-files-connect-server-dialog-main.c',
    'super-files-connect-server-operation.c'
  ],
  include_directories: [ rootInclude, ],
  c_args: super_files_definitions,
  dependencies: super_files_deps,
  install: true
)

super_files_open_with = executable('super-files-open-with',
  [ 'super-files-open-with-main.c' ],
  include_directories: [ rootInclude, ],
  c_args: super_files_definitions,
  dependencies: super_files_deps,
  install: true
)

# LibExecs
super_files_extensions_list = executable('super-files-extensions-list',
  [ 'super-files-extensions-list.c' ],
  include_directories: [ rootInclude, ],
  c_args: super_files_definitions,
  dependencies: [ super_files_deps ],
  install: true,
  install_dir: libExecPath,
)
