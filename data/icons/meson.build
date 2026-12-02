publicIcons = [
  'hicolor/apps/16x16/super-files.png',
  'hicolor/apps/22x22/super-files.png',
  'hicolor/apps/24x24/super-files.png',
  'hicolor/apps/32x32/super-files.png',
  'hicolor/apps/scalable/super-files.svg',
  'hicolor/actions/16x16/super-files-eject.png',
  'hicolor/actions/16x16/menu-bullet.png',
  'hicolor/actions/16x16/menu-sort-up.png',
  'hicolor/actions/16x16/menu-sort-up-free.png',
  'hicolor/actions/16x16/menu-sort-down.png',
  'hicolor/actions/16x16/menu-sort-down-free.png',
  'hicolor/actions/16x16/menu-sort-right.png',
  'hicolor/actions/16x16/menu-sort-right-free.png',
  'hicolor/actions/16x16/menu-sort-left.png',
  'hicolor/actions/16x16/menu-sort-left-free.png',
  'hicolor/actions/16x16/menu-none.png',
  'hicolor/actions/32x32/super-files-eject.png',
  'hicolor/actions/scalable/super-files-location-symbolic.svg',
  'hicolor/actions/scalable/super-files-location-symbolic-rtl.svg',
  'hicolor/actions/scalable/super-files-sidebar-hide-symbolic.svg',
  'hicolor/actions/scalable/super-files-sidebar-hide-symbolic-rtl.svg',
  'hicolor/actions/scalable/super-files-sidebar-show-symbolic.svg',
  'hicolor/actions/scalable/super-files-sidebar-show-symbolic-rtl.svg',
  'hicolor/actions/scalable/super-files-preview-hide-symbolic.svg',
  'hicolor/actions/scalable/super-files-preview-hide-symbolic-rtl.svg',
  'hicolor/actions/scalable/super-files-preview-show-symbolic.svg',
  'hicolor/actions/scalable/super-files-preview-show-symbolic-rtl.svg',
  'hicolor/actions/scalable/super-files-sidebar-tree-symbolic.svg',
  'hicolor/actions/scalable/super-files-sidebar-tree-symbolic-rtl.svg',
  'hicolor/actions/scalable/super-files-sidebar-places-symbolic.svg',
  'hicolor/actions/scalable/super-files-auto-arrange-symbolic.svg',
  'hicolor/actions/scalable/super-files-desktop-scale-symbolic.svg',
  'hicolor/actions/scalable/super-files-horizontal-layout-symbolic.svg',
  'hicolor/actions/scalable/super-files-horizontal-layout-wide-symbolic.svg',
  'hicolor/actions/scalable/super-files-vertical-layout-symbolic.svg',
  'hicolor/actions/scalable/super-files-vertical-layout-wide-symbolic.svg',
  'hicolor/actions/scalable/super-files-recursive-search-symbolic.svg',
  'hicolor/actions/scalable/super-files-recursive-search-symbolic-rtl.svg',
  'hicolor/status/scalable/super-files-progress-0-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-10-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-20-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-30-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-40-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-50-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-60-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-70-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-80-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-90-symbolic.svg',
  'hicolor/status/scalable/super-files-progress-100-symbolic.svg',
]
privateIcons = [
  'hicolor/emblems/16x16/emblem-note.png',
  'hicolor/emblems/24x24/emblem-note.png',
  'hicolor/emblems/48x48/emblem-note.png',
]
noInstallIcons = [
  'hicolor/apps/16x16/super-files.svg',
  'hicolor/apps/22x22/super-files.svg',
  'hicolor/apps/32x32/super-files.svg',
]

foreach icon : publicIcons
  nameParts = icon.split('/')
  theme   = nameParts[0]
  context = nameParts[1]
  size    = nameParts[2]
  file    = nameParts[3]
  install_data(icon,
    install_dir: join_paths(get_option('datadir'), 'icons', theme, size, context)
  )
endforeach


foreach icon : privateIcons
  nameParts = icon.split('/')
  theme   = nameParts[0]
  context = nameParts[1]
  size    = nameParts[2]
  file    = nameParts[3]
  install_data(icon,
    install_dir: join_paths(get_option('datadir'), 'super-files', 'icons', theme, size, context)
  )
endforeach

