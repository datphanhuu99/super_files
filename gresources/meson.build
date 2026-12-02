gresources = gnome.compile_resources(
  'super-files-resources', 'super-files.gresource.xml',
  source_dir: '.',
  c_name: 'super_files',
  install_header: false,
  install: false
)

layout_editor_gresources = gnome.compile_resources(
  'super-files-action-layout-editor-resources', 'super-files-action-layout-editor.gresource.xml',
  source_dir: '.',
  gresource_bundle: true,
  install: true,
  install_dir: superFilesDataPath
)
