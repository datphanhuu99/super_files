
super_files_i18n_header = [
  'super-files-extension-i18n.h'
]

super_files_extension_sources = [
  gresources,
  'super-files-column-provider.c',
  'super-files-column.c',
  'super-files-desktop-preferences.c',
  'super-files-extension-private.h',
  'super-files-file-info.c',
  'super-files-info-provider.c',
  'super-files-location-widget-provider.c',
  'super-files-menu-item.c',
  'super-files-menu-provider.c',
  'super-files-name-and-desc-provider.c',
  'super-files-property-page-provider.c',
  'super-files-property-page.c',
  'super-files-menu.c',
  'super-files-simple-button.c',
]

super_files_extension_headers = [
  'super-files-column-provider.h',
  'super-files-column.h',
  'super-files-desktop-preferences.h',
  'super-files-extension-types.h',
  'super-files-file-info.h',
  'super-files-info-provider.h',
  'super-files-location-widget-provider.h',
  'super-files-menu-item.h',
  'super-files-menu-provider.h',
  'super-files-name-and-desc-provider.h',
  'super-files-property-page-provider.h',
  'super-files-property-page.h',
  'super-files-menu.h',
  'super-files-simple-button.h',
]

super_files_extension_incdir = include_directories('.')

super_files_extension_deps = [ glib, gtk ]

super_files_extension_lib = shared_library('super-files-extension',
  super_files_extension_sources + super_files_i18n_header,
  dependencies: super_files_extension_deps,
  include_directories: [ rootInclude, ],
  install: true,
  version: '1.4.0',
  link_args: [ '-Wl,-no-undefined' ],
)

install_headers(super_files_extension_headers,
  subdir: join_paths('super-files', 'libsuper-files-extension')
)

super_files_extension = declare_dependency(
  include_directories: include_directories('.'),
  link_with: [ super_files_extension_lib ],
  dependencies: super_files_extension_deps,
)

typelibdir = go_intr.get_variable(pkgconfig: 'typelibdir',
  pkgconfig_define: ['libdir', join_paths(get_option('prefix'), get_option('libdir'))]
)

gnome.generate_gir(super_files_extension_lib,
  sources: super_files_extension_sources + super_files_extension_headers,
  nsversion: '3.0',
  namespace: 'SuperFiles',
  identifier_prefix: 'SuperFiles',
  symbol_prefix: 'super_files',
  export_packages: 'libsuper-files-extension',
  includes: [ 'Gtk-3.0', 'Gio-2.0', 'GLib-2.0', ],
  include_directories: [ rootInclude, ],
  install_dir_typelib: typelibdir,
  install: true,
)

pkgconfig.generate(filebase: 'libsuper-files-extension',
  name: 'libsuper-files-extension',
  description: 'A library to create Super Files view extensions',
  version: meson.project_version(),
  requires: [ 'gio-2.0', 'glib-2.0', 'gtk+-3.0' ],
  libraries: super_files_extension_lib,
  subdirs: 'super-files',
  variables: 'extensiondir=${libdir}/@0@/@1@'.format('super-files', 'extensions-3.0'),
)

