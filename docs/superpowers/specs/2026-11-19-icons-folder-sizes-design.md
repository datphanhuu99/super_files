# Custom icons and recursive folder sizes

## Scope

Add Change Icon… and Reset Icon to the places sidebar and file selection menus, and a persistent Show Folder Sizes toggle to View. Preserve GTK3 conventions and the existing worktree changes. Do not commit or push.

## Approach

Reuse XAppIconChooserDialog, already required and used by Properties, for theme names and local image paths. Store sidebar overrides by place URI in a new GSettings dictionary. This provides change notifications across windows; a separate key file would require additional synchronization and error handling. Sidebar overrides are independent of file metadata so customizing a place does not also change the folder in a view.

For selected files, write the existing custom-icon/custom-icon-name metadata, clear the alternate representation, and invalidate icon attributes as needed. Reset clears both metadata keys. Keep references to the selection while the chooser is open.

Use the existing asynchronous deep-count machinery rather than a new filesystem walker. Views own deep-count subscriptions and remove them on navigation, disable, and disposal. Do not cancel subscriptions owned by Properties or another view. Completion notifications update display and sorting.

## Folder size behavior

A new boolean GSettings key defaults to false. View exposes a translated Show Folder Sizes toggle with an available keyboard shortcut. Enabling it updates open views immediately. Size cells and size captions show recursive logical byte totals for folders; pending results display …. Files retain their existing size representation. Disabling restores folder item counts.

Size sorting compares recursive totals when enabled and reorders on completion. Preserve the existing ascending/descending controls, with descending placing the largest totals first. Preserve folder-first preferences. Reuse existing unreadable-directory and symbolic-link handling of deep counts.

## Translation

Wrap new UI strings in gettext. There is currently no po directory and the Meson po subdirectory is commented out; do not introduce a new translation subsystem for these features. If an existing usable Vietnamese catalog is found during implementation, update it.

## Verification

Add focused regression checks where the repository test infrastructure supports them. Run Python tests under test/, validate GSettings and UI XML, and run ./docker/build.sh. Report Docker unavailability if it cannot run. Report modified files, usage, and verification limits without claiming unperformed GUI checks.
