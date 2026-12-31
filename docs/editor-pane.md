# Embedded editor (Super Files)

F4 opens the selected file in a tab beside the file view (`src/super-files-editor-pane.c`).

- Tabs, Ctrl+S, find/replace (Ctrl+F, Ctrl+H, F3), minimap (Ctrl+Shift+M, remembered in `org.superfiles.preferences editor-show-minimap`).
- Multiple cursors (`src/super-files-editor-multicursor.c`): Ctrl+click, Ctrl+D (next occurrence), Alt+Shift+Up/Down. With several cursors the arrows, Home/End, Shift+movement, typing, Backspace, Delete, Enter, Ctrl+C/X/V apply to all of them; pasting as many lines as cursors gives one line per cursor. Esc, a plain click, PageUp/PageDown, Ctrl+Z / Ctrl+Y and opening the find bar go back to one cursor.

Known limits: undo/redo restore the primary cursor only (the extra cursors are dropped when you press Ctrl+Z); no multi-cursor PageUp/PageDown; a read-only file can get extra cursors to select and copy, but cannot be edited.
