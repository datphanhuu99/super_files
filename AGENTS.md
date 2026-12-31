# AGENTS.md — super_file

## Mục đích
Super Files: trình quản lý file cho Cinnamon, fork của Linux Mint Nemo. Thêm action **Open SSH Terminal Here** cho thư mục SFTP (`docs/ssh-terminal.md`). Binary/gói `super-files`, schema `org.superfiles`.

## Stack
C, GTK3, Meson/Ninja. Upstream: linuxmint/nemo.

## Build/test
- Chuẩn: `/mnt/workspace/datphan/project/_docker/build.sh super_file` (meson+ninja trong Docker, `-Dvideo_preview=false`, ra `_out/super_file/`).
- Tay: `meson setup build && ninja -C build && meson test -C build`.

## Chạy để test UI/UX
Cài bản build, chạy `super-files` trên Cinnamon/X11. Chụp: `import -window root shot.png` hoặc `gnome-screenshot -f shot.png`.

## Bản đồ thư mục
- `src/`: ứng dụng chính (cửa sổ, view, sidebar).
- `libsuper-files-extension/`, `libsuper-files-private/`: API extension + thư viện nội bộ.
- `eel/`, `cut-n-paste-code/`: helper kế thừa.
- `data/`, `gresources/`: schema, .desktop, UI, icon.
- `files/`, `action-layout-editor/`: file hệ thống và trình sửa action.
- `docs/`: tài liệu fork. `docker/`: build container. `test/`: test.
- `meson.build`, `meson_options.txt`: build.

## Bỏ qua khi đọc
`build/`, `debian/`, `*.pot`, `po/`, `ChangeLog`, `NEWS`, `COPYING*`.

## Lệch chuẩn
Fork Nemo: giữ style/tên upstream; chỉ áp chuẩn cho phần thêm (SSH terminal, đổi tên super-files). Remote: `dat`, `forgejo`.

## Test editor nhúng (TL-21/22)
Cần `_docker/build.sh super_file` trước (verify.sh build rồi mới chạy). Test C trong builder với Xvfb riêng :96:
```
test/run-editor-tests.sh unit
```
Chạy riêng: `DISPLAY=:99 /work/super_file/build/test/test-super-files-editor-pane` (trong builder, mount source đúng đường dẫn thật + `-v build-work:/work`).

## E2E editor nhúng
App thật trên Xvfb riêng :97, xdotool: đóng khi chưa lưu (Ctrl+Q/W), Ctrl+S, Ctrl+F/Ctrl+H/Tab/Replace All/Esc. `E2E_BREAK=1` cố ý làm hỏng một assert.
```
test/e2e-editor.sh
```
