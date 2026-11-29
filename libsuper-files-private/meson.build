
dbusBuiltSources = gnome.gdbus_codegen('super-files-generated',
  join_paths(meson.project_source_root(), 'data', 'dbus-interfaces.xml'),
  interface_prefix: 'org.superfiles.',
  namespace: 'SuperFilesDBus',
  object_manager: true
)

super_files_private_sources = [
  dbusBuiltSources,
  'super-files-action-manager.c',
  'super-files-action.c',
  'super-files-bookmark.c',
  'super-files-cell-renderer-disk.c',
  'super-files-centered-placement-grid.c',
  'super-files-clipboard-monitor.c',
  'super-files-clipboard.c',
  'super-files-column-chooser.c',
  'super-files-column-utilities.c',
  'super-files-dbus-manager.c',
  'super-files-debug.c',
  'super-files-default-file-icon.c',
  'super-files-desktop-directory-file.c',
  'super-files-desktop-directory.c',
  'super-files-desktop-icon-file.c',
  'super-files-desktop-link-monitor.c',
  'super-files-desktop-link.c',
  'super-files-desktop-metadata.c',
  'super-files-desktop-utils.c',
  'super-files-directory-async.c',
  'super-files-directory.c',
  'super-files-dnd.c',
  'super-files-entry.c',
  'fzy-match.c',
  'super-files-fzy-utils.c',
  'super-files-file-changes-queue.c',
  'super-files-file-conflict-dialog.c',
  'super-files-file-dnd.c',
  'super-files-file-operations.c',
  'super-files-file-queue.c',
  'super-files-file-undo-manager.c',
  'super-files-file-undo-operations.c',
  'super-files-file-utilities.c',
  'super-files-file.c',
  'super-files-global-preferences.c',
  'super-files-icon-canvas-item.c',
  'super-files-icon-container.c',
  'super-files-icon-dnd.c',
  'super-files-icon-info.c',
  'super-files-job-queue.c',
  'super-files-lib-self-check-functions.c',
  'super-files-malloc-utils.c',
  'super-files-link.c',
  'super-files-merged-directory.c',
  'super-files-metadata.c',
  'super-files-mime-application-chooser.c',
  'super-files-module.c',
  'super-files-monitor.c',
  'super-files-mount-operation.c',
  'super-files-placement-grid.c',
  'super-files-places-tree-view.c',
  'super-files-preview-details.c',
  'super-files-preview-image.c',
  'super-files-preview-image-info.c',
  'super-files-preview-info.c',
  'super-files-program-choosing.c',
  'super-files-progress-info-manager.c',
  'super-files-progress-info.c',
  'super-files-query.c',
  'super-files-recent.c',
  'super-files-search-directory-file.c',
  'super-files-search-directory.c',
  'super-files-search-engine-advanced.c',
  'super-files-search-engine.c',
  'super-files-selection-canvas-item.c',
  'super-files-separator-action.c',
  'super-files-signaller.c',
  'super-files-thumbnails.c',
  'super-files-trash-monitor.c',
  'super-files-tree-view-drag-dest.c',
  'super-files-ui-utilities.c',
  'super-files-undo-manager.c',
  'super-files-undo-signal-handlers.c',
  'super-files-undo-transaction.c',
  'super-files-undo.c',
  'super-files-vfs-directory.c',
  'super-files-vfs-file.c',
  'super-files-widget-action.c',
  'super-files-widget-menu-item.c',
  'super-files-writeback-pacer.c',
]

super_files_private_deps = [
  cinnamon, eel, gail, gio_unix, glib, gmodule, gtk, json, math, super_files_extension, x11, xapp
]

if libexif_enabled
  super_files_private_sources += 'super-files-exif-utils.c'
  super_files_private_deps += libexif
endif

if tracker_enabled
  super_files_private_sources += 'super-files-search-engine-tracker.c'
  super_files_private_deps += tracker_sparql
endif

if libselinux_enabled
  super_files_private_deps += libselinux
endif

if video_preview_enabled
  super_files_private_sources += ['super-files-preview-media-info.c', 'super-files-preview-video.c']
  super_files_private_deps += [gstreamer, gst_pbutils, gst_app, gst_video]
endif

if gtk_layer_shell_enabled
  super_files_private_deps += gtk_layer_shell
endif

super_files_private_lib = static_library('super-files-private',
  super_files_private_sources,
  dependencies: super_files_private_deps,
  include_directories: [ rootInclude, ],
  c_args: super_files_definitions,
)

super_files_private = declare_dependency(
  include_directories: include_directories('.'),
  link_with: [ super_files_private_lib ],
  dependencies: super_files_private_deps,
)

install_data('org.superfiles.gschema.xml',
    install_dir: join_paths(get_option('datadir'), 'glib-2.0', 'schemas')
)
