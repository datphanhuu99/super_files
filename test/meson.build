
python3 = find_program('python3')
test('Icons and folder size settings test', python3,
  args: [files('test_super_files_icons_and_sizes.py')],
)

test('Folder sizes test',
  executable('test-super-files-folder-sizes',
    ['test-super-files-folder-sizes.c'],
    include_directories: [rootInclude],
    dependencies: [gtk, super_files_private],
  ),
)
test('SSH Terminal test', python3,
  args: [files('test_super_files_ssh_terminal.py')],
)

test('SSH Save Host test', python3,
  args: [files('test_super_files_ssh_save_host.py')],
)

test('Search Engine test',
  executable('test-super-files-search-engine',
    [ 'test-super-files-search-engine.c' ],
    include_directories: [ rootInclude, ],
    dependencies: [ gtk, super_files_private ],
  ),
  args: []
)

test('Directory Async test',
  executable('test-super-files-directory-async',
    [ 'test-super-files-directory-async.c' ],
    include_directories: [ rootInclude, ],
    dependencies: [ gtk, super_files_private ],
  ),
  args: []
)

test('Copy test',
  executable('test-super-files-copy',
    [ 'test-copy.c', 'test.c' ],
    include_directories: [ rootInclude, ],
    dependencies: [ gtk, super_files_private ],
    c_args: super_files_definitions,
  ),
  args: []
)

test('Content Search test',
  executable('test-super-files-search-content',
    [ 'test-super-files-search-content.c' ],
    include_directories: [ rootInclude, ],
    dependencies: [ gtk, super_files_private ],
  ),
  args: []
)

test('Editor Pane test',
  executable('test-super-files-editor-pane',
    [ 'test-super-files-editor-pane.c', '../src/super-files-editor-pane.c', '../src/super-files-editor-search.c', '../src/super-files-editor-multicursor.c' ],
    include_directories: [ rootInclude, include_directories('../src') ],
    dependencies: [ gtk, gtksourceview ],
  ),
  args: []
)

test('Editor Pane dark theme test',
  executable('test-super-files-editor-pane-dark',
    [ 'test-super-files-editor-pane.c', '../src/super-files-editor-pane.c', '../src/super-files-editor-search.c', '../src/super-files-editor-multicursor.c' ],
    include_directories: [ rootInclude, include_directories('../src') ],
    dependencies: [ gtk, gtksourceview ],
  ),
  args: [ '-p', '/editor-pane/dark-scheme' ],
  env: { 'GTK_THEME': 'Adwaita:dark' },
)
