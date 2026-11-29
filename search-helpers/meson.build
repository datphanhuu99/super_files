libgsf = dependency('libgsf-1', required: true)

mso_to_txt_sources = [
  'super-files-mso-to-txt.c'
]

mso_to_txt = executable('super-files-mso-to-txt',
  mso_to_txt_sources,
  dependencies: [libgsf, gio, glib],
  install: true
)

ppt_to_txt_sources = [
  'super-files-ppt-to-txt.c'
]

ppt_to_txt = executable('super-files-ppt-to-txt',
  ppt_to_txt_sources,
  dependencies: [gio, glib],
  install: true
)

install_data(
    ['super-files-xls-to-txt', 'super-files-odf-to-txt'],
    install_dir: join_paths(get_option('prefix'), get_option('bindir')),
    install_mode: 'rwxr-xr-x'
)

install_data(
    'epub2text.super_files_search_helper',
    'mso.super_files_search_helper',
    'mso-ppt.super_files_search_helper',
    'mso-xls.super_files_search_helper',
    'odf.super_files_search_helper',
    install_dir: join_paths(superFilesDataPath, 'search-helpers')
)

install_data(
    'super-files-epub2text',
    install_dir: get_option('bindir')
)

subdir('third-party')