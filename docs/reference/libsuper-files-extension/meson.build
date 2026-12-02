
docConf = configuration_data()
docConf.set('SUPER_FILES_EXTENSION_VERSION_INFO', SUPER_FILES_EXTENSION_VERSION_INFO)

configure_file(
  input : 'version.xml.in',
  output: 'version.xml',
  configuration: docConf
)

gnome.gtkdoc('libsuper-files-extension',
  main_xml: 'libsuper-files-extension-docs.xml',
  src_dir: join_paths(meson.project_source_root(), 'libsuper-files-extension'),
  dependencies: super_files_extension,
  install: true,
  gobject_typesfile: 'libsuper-files-extension.types',
  install_dir: 'libsuper-files-extension',
  scan_args: [
    '--rebuild-types',
    '--ignore-headers="config.h"' ]
)
