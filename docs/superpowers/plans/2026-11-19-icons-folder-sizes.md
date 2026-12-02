# Custom icons and folder sizes Implementation Plan

> Execute inline with executing-plans; user approved implementation without further questions. No commits or pushes.

**Goal:** Implement the three features in the approved design.
**Architecture:** Reuse XApp chooser and custom-icon metadata. Keep sidebar overrides in a GSettings dictionary. Subscribe views to existing asynchronous deep counts and use totals for size formatting and comparison.
**Tech Stack:** C, GTK3, GLib/GSettings, libxapp, Meson.
**Spec:** docs/superpowers/specs/2026-11-19-icons-folder-sizes-design.md

## Constraints and review focus

Preserve existing uncommitted work. No po subsystem exists. Verify cancellation on navigation, selection lifetime across dialogs, reset of both icon metadata keys, empty folders, pending sizes, and updates in multiple windows.

## Tasks

- [x] Add regression tests for schema defaults, persistent URI overrides, reset, menu placement and shortcut availability. Run before implementation to establish missing features.
- [x] Add preference keys in libsuper-files-private/org.superfiles.gschema.xml and super-files-global-preferences.h. Add shared chooser in src/super-files-icon-chooser.[ch] and register in src/meson.build.
- [x] Add sidebar actions, URI override rendering and settings notifications in src/super-files-places-sidebar.c and its UI XML. Add selection actions to src/super-files-view.c and directory-view UI XML.
- [x] Add Show Folder Sizes toggle (Ctrl+Shift+S), view-owned deep-count monitors, recursive size formatting/comparison in super-files-file.c, and folder size caption in super-files-icon-view-container.c.
- [x] Run Python tests, strict schema validation and Docker build; fix failures. Review lifecycle, sorting and pending-count behavior before reporting.

## Execution notes

- Native GTK/xapp development packages are unavailable; Docker is available and will compile the C implementation.
- Use the current worktree because the user's extensive uncommitted rename is required to build this fork. No git mutation is needed.

## Verification results

- Python: `/usr/bin/python3 -m unittest discover -s test -p 'test*.py'`: 16 passed, no skips.
- Strict schema validation and `git diff --check`: passed.
- `./docker/build.sh`: passed after removing an unnecessary internal change-notification call from the icon helper. Artifact: `docker/dist/super-files.tar.gz`.
- New C tests run under Xvfb in Docker: label/empty/pending formatting, sort directions, folder-first behavior, asynchronous recursive counts, independent owners, cancellation, and refreshed totals after a payload change passed.
- Regression check: compiling the C size-label test against the original file implementation fails with `1 item` instead of the expected byte label; restored implementation passes.
- Review found stale completed deep counts on re-entry/re-enable; subscription startup now explicitly recomputes cached folder counts while leaving running counts alone.
- No commits or pushes. No po directory exists; new labels use gettext.
