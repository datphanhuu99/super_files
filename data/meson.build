
################################################################################

desktopFiles = [
  'super-files-autorun-software.desktop',
  'super-files-autostart.desktop',
  'super-files.desktop',
]

install_data(desktopFiles,
  install_dir: join_paths(get_option('datadir'), 'applications')
)

################################################################################
dataConf = configuration_data()
dataConf.set('bindir', join_paths(get_option('prefix'), get_option('bindir')))

dbusFiles = [
  configure_file(
    input : 'super-files.service.in',
    output: 'super-files.service',
    configuration: dataConf,
  ),

  configure_file(
    input : 'super-files.FileManager1.service.in',
    output: 'super-files.FileManager1.service',
    configuration: dataConf,
  ),
]

install_data(dbusFiles,
  install_dir: join_paths(get_option('datadir'), 'dbus-1', 'services')
)

################################################################################

# super-files.xml is generated from super-files.xml.in by ../generate_additional_file
install_data('super-files.xml',
  install_dir: join_paths(get_option('datadir'), 'mime', 'packages')
)

################################################################################
dataConf = configuration_data()
dataConf.set('bindir', join_paths(get_option('prefix'), get_option('bindir')))

rootPolicyFile = configure_file(
  input : 'org.superfiles.root.policy.in',
  output: 'org.superfiles.root.policy',
  configuration: dataConf,
)

install_data(rootPolicyFile,
  install_dir: join_paths(get_option('datadir'), 'polkit-1', 'actions')
)

foreach lang_file: ['super_files_action.lang', 'super_files_search_helper.lang']
  foreach sv_dir: ['gtksourceview-2.0', 'gtksourceview-3.0', 'gtksourceview-4']
    install_data(lang_file,
      install_dir: join_paths(get_option('datadir'), sv_dir, 'language-specs')
    )
  endforeach
endforeach

################################################################################

subdir('icons')
