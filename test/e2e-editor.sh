#!/bin/bash
# E2E editor nhúng: chạy app thật (trong builder, cần bản build mới nhất trong _out/super_file/latest)
# trên Xvfb riêng, điều khiển bằng xdotool từ host. Kiểm: Ctrl+Q/Ctrl+W khi chưa lưu phải hỏi, không mất chữ;
# Ctrl+S lưu được. Cần: docker, Xvfb, xdotool, ảnh builder-linux:22.04.
set -u
ROOT=/mnt/workspace/datphan/project
TAR=$ROOT/_out/super_file/super-files-latest.tar.gz
D=97; T=$(mktemp -d /tmp/sf-e2e.XXXXXX); mkdir -p "$T/root" "$T/data"; chmod 777 "$T/data"
fail() { echo "FAIL: $*"; xwd -root -display :$D -silent 2>/dev/null | convert xwd:- /tmp/sf-e2e-fail.png 2>/dev/null || ffmpeg -loglevel error -y -f x11grab -video_size 1280x800 -i :$D -frames:v 1 /tmp/sf-e2e-fail.png; # --- tìm/thay (TL-22): Ctrl+F, Enter, Esc trả focus, Ctrl+H thay tất cả ---
save() { xdotool key ctrl+s; sleep 2; }
xdotool mousemove 900 400 click 1; sleep 0.5
xdotool key ctrl+f; sleep 0.5; xdotool type "ZZ"; sleep 0.5; xdotool key Return; sleep 0.5; xdotool key Escape; sleep 0.5
xdotool type "Y"; sleep 0.5; save      # Esc trả focus về editor; chữ gõ thay vùng đang chọn (ZZ)
grep -q Y "$T/data/a.txt" && ! grep -q ZZ "$T/data/a.txt" || fail "Ctrl+F/Esc: Y chưa thay ZZ (focus không về editor?)"
xdotool key ctrl+h; sleep 0.5; xdotool type "Y"; sleep 0.5
xdotool mousemove 735 144 click 1; xdotool type "Q"; sleep 0.5          # ô thay
xdotool mousemove 1037 144 click 1; sleep 1                              # Replace All
save
grep -q Q "$T/data/a.txt" && ! grep -q Y "$T/data/a.txt" || fail "Ctrl+H Replace All không thay Y bằng Q"
xdotool key Escape; sleep 0.5; xdotool type "!"; save
grep -q '!' "$T/data/a.txt" || fail "Esc từ ô thay không trả focus về editor"
docker rm -f sf-e2e >/dev/null 2>&1; kill $XPID 2>/dev/null; exit 1; }
tar -xzf "$TAR" -C "$T/root" || fail "không giải nén $TAR"
printf 'hello\n' > "$T/data/a.txt"; chmod 666 "$T/data/a.txt"
Xvfb :$D -screen 0 1280x800x24 >/dev/null 2>&1 & XPID=$!; sleep 2
export DISPLAY=:$D
docker rm -f sf-e2e >/dev/null 2>&1
docker run -d --name sf-e2e -u 0 -e HOME=/tmp/home -e DISPLAY=:$D \
  -e XDG_DATA_DIRS=/tmp/sfroot/usr/share:/usr/share -e GSETTINGS_SCHEMA_DIR=/tmp/sfroot/usr/share/glib-2.0/schemas \
  -e LD_LIBRARY_PATH=/tmp/sfroot/usr/lib/x86_64-linux-gnu \
  -v /tmp/.X11-unix:/tmp/.X11-unix -v "$T/root":/tmp/sfroot -v "$T/data":/tmp/data builder-linux:22.04 \
  bash -c 'glib-compile-schemas $GSETTINGS_SCHEMA_DIR; dbus-run-session -- /tmp/sfroot/usr/bin/super-files --no-desktop /tmp/data' >/dev/null
for i in $(seq 40); do W=$(xdotool search --onlyvisible --class super-files 2>/dev/null | tail -1); [ -n "$W" ] && break; sleep 1; done
[ -n "${W:-}" ] || fail "cửa sổ super-files không lên"
sleep 3; xdotool windowsize $W 1100 650 windowmove $W 0 0; xdotool windowfocus $W; sleep 1
alive() { docker exec sf-e2e pgrep -x super-files >/dev/null; }
xdotool mousemove 230 110 click 1; sleep 1; xdotool key F4; sleep 2
xdotool mousemove 900 300 click 1; xdotool type "ZZ"; sleep 1
for k in ctrl+q ctrl+w; do
  xdotool key $k; sleep 2
  alive || fail "$k thoát không hỏi khi chưa lưu"
  grep -q ZZ "$T/data/a.txt" && fail "$k đã ghi file"
  Dlg=$(xdotool search --onlyvisible --class super-files | grep -v "^$W$" | tail -1)   # hộp hỏi: Huỷ giữ nguyên
  [ -n "$Dlg" ] && { xdotool windowfocus $Dlg; sleep 0.5; xdotool key Escape; sleep 1; }
  xdotool windowfocus $W; sleep 0.5
done
xdotool mousemove 900 300 click 1; sleep 0.5; xdotool key ctrl+s; sleep 2
grep -q ZZ "$T/data/a.txt" || fail "Ctrl+S không lưu"
docker rm -f sf-e2e >/dev/null 2>&1; kill $XPID 2>/dev/null; rm -rf "$T"
echo "OK e2e-editor"
