#!/bin/bash
# E2E editor nhúng: chạy app thật (trong builder, cần bản build mới nhất trong _out/super_file/latest)
# trên Xvfb riêng, điều khiển bằng xdotool từ host. Kiểm: Ctrl+Q/Ctrl+W khi chưa lưu phải hỏi, không mất chữ;
# Ctrl+S lưu; tìm/thay (Ctrl+F, Enter, Esc trả focus, Ctrl+H vào ô thay, Tab, Replace All).
# Cần: docker, Xvfb, xdotool, ảnh builder-linux:22.04. E2E_BREAK=1 cố ý làm hỏng một assert (để thấy FAIL).
set -u
ROOT=/mnt/workspace/datphan/project
TAR=$ROOT/_out/super_file/super-files-latest.tar.gz
D=${E2E_DISPLAY:-97}; T=$(mktemp -d /tmp/sf-e2e.XXXXXX); mkdir -p "$T/root" "$T/data"; chmod 777 "$T/data"
cleanup() { docker rm -f sf-e2e >/dev/null 2>&1; kill ${XPID:-} 2>/dev/null; rm -rf "$T"; }
fail() {
  echo "FAIL: $*"
  ffmpeg -loglevel error -y -f x11grab -video_size 1280x800 -i :$D -frames:v 1 /tmp/sf-e2e-fail.png 2>/dev/null
  cleanup; exit 1
}
tar -xzf "$TAR" -C "$T/root" || fail "không giải nén $TAR"
printf 'hello\n' > "$T/data/a.txt"; printf 'bee\n' > "$T/data/b.txt"; printf 'foo bar foo baz foo\n' > "$T/data/m.txt"; chmod 666 "$T/data/a.txt" "$T/data/b.txt" "$T/data/m.txt"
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
save() { xdotool key ctrl+s; sleep 2; }
has() { grep -q -- "$1" "$T/data/a.txt"; }
hasb() { grep -q -- "$1" "$T/data/b.txt"; }
# hộp hỏi (cửa sổ phụ của app): Escape = Huỷ
dismiss() { local d; d=$(xdotool search --onlyvisible --class super-files | grep -v "^$W$" | tail -1); [ -n "$d" ] && { xdotool windowfocus $d; sleep 0.5; xdotool key Escape; sleep 1; }; xdotool windowfocus $W; sleep 0.5; }

# --- đóng khi chưa lưu ---
xdotool mousemove 230 110 click 1; sleep 1; xdotool key F4; sleep 2
xdotool mousemove 900 300 click 1; xdotool type "ZZ"; sleep 1
for k in ctrl+q ctrl+w; do
  xdotool key $k; sleep 2
  alive || fail "$k thoát không hỏi khi chưa lưu"
  has ZZ && fail "$k đã ghi file"
  Dlg=$(xdotool search --onlyvisible --class super-files | grep -v "^$W$" | tail -1)   # hộp hỏi: Huỷ giữ nguyên
  [ -n "$Dlg" ] && { xdotool windowfocus $Dlg; sleep 0.5; xdotool key Escape; sleep 1; }
  xdotool windowfocus $W; sleep 0.5
done
xdotool mousemove 900 300 click 1; sleep 0.5; save
has ZZ || fail "Ctrl+S không lưu"

# --- tìm: Ctrl+F, Enter chọn ZZ, Esc đóng thanh và trả focus (gõ Y thay vùng chọn) ---
xdotool mousemove 900 400 click 1; sleep 0.5
xdotool key ctrl+f; sleep 0.5; xdotool type "ZZ"; sleep 0.5; xdotool key Return; sleep 0.5; xdotool key Escape; sleep 0.5
xdotool type "Y"; sleep 0.5; save
has Y && ! has ZZ || fail "Ctrl+F/Esc: Y chưa thay ZZ (Esc không trả focus về editor?)"

# --- thay: Ctrl+H vào thẳng ô Replace; shift+Tab về Find; Tab Tab Tab tới Replace All ---
xdotool key ctrl+h; sleep 0.5; xdotool type "Q"; sleep 0.3          # focus phải ở ô Replace
xdotool key shift+Tab; sleep 0.3; xdotool type "Y"; sleep 0.5       # Find (Tab từ Replace lùi về Find)
xdotool key Tab; sleep 0.2; xdotool key Tab; sleep 0.2; xdotool key Tab; sleep 0.2   # Replace -> nút Replace -> Replace All
xdotool key Return; sleep 1
# focus về editor sau Replace All: Ctrl+Z hoàn tác ngay (một bước), Ctrl+Shift+Z làm lại
xdotool key ctrl+z; sleep 0.5; save
has Y && ! has Q || fail "Ctrl+Z ngay sau Replace All không hoàn tác (focus không về editor?)"
xdotool key ctrl+shift+z; sleep 0.5; save
if [ "${E2E_BREAK:-0}" = 1 ]; then has NOPE || fail "E2E_BREAK: assert cố ý hỏng (chứng minh khối tìm/thay có chạy)"; fi
has Q && ! has Y || fail "Ctrl+H/Tab/Replace All: không thay Y bằng Q"
# Esc (focus đang ở nút Replace All) đóng thanh, gõ tiếp vào editor
xdotool key Escape; sleep 0.5; xdotool type "!"; save
has '!' || fail "Esc từ thanh tìm/thay không trả focus về editor"
# Esc khi focus trong editor mà thanh đang mở: đóng thanh (chữ gõ sau đó vào editor)
xdotool key ctrl+f; sleep 0.5; xdotool mousemove 900 450 click 1; sleep 0.3; xdotool key Escape; sleep 0.5
xdotool type "#"; save
has '#' || fail "Esc trong editor khi thanh mở không đóng thanh / mất focus"

# --- nhiều tab (TL-23) ---
xdotool mousemove 230 110 click 1; sleep 0.5; xdotool key Right; sleep 0.5; xdotool key F4; sleep 2   # b.txt (ô kế a.txt): tab mới
xdotool mousemove 900 400 click 1; xdotool type "B1"; sleep 0.5
xdotool mousemove 230 110 click 1; sleep 1; xdotool key F4; sleep 2          # a.txt đã mở: nhảy về tab a, không mở thêm
xdotool mousemove 900 400 click 1; xdotool type "J"; sleep 0.5; save
has J || fail "mở lại a.txt không nhảy về tab cũ (J không vào a.txt)"
hasb B1 && fail "Ctrl+S ghi nhầm tab b"
xdotool key ctrl+Tab; sleep 0.5                                              # sang tab b (bẩn)
xdotool key ctrl+w; sleep 2
alive || fail "Ctrl+W trong editor đóng cả cửa sổ"
dismiss                                                                       # tab b bẩn: hỏi, Huỷ giữ nguyên
xdotool key ctrl+q; sleep 2
alive || fail "Ctrl+Q thoát khi tab b chưa lưu"
dismiss
xdotool key ctrl+s; sleep 2
hasb B1 || fail "Ctrl+S không lưu tab b"
xdotool key ctrl+shift+Tab; sleep 0.5; xdotool key ctrl+w; sleep 1            # đóng tab a (sạch), không hỏi
alive || fail "đóng tab a làm thoát app"
xdotool key ctrl+w; sleep 1                                                   # tab b cuối: đóng, ẩn khung
alive || fail "đóng tab cuối làm thoát app"
# Ctrl+W khi focus ở danh sách file (ngoài editor) mà editor còn chữ chưa lưu: không được đóng cửa sổ im lặng
xdotool mousemove 230 110 click 1; sleep 1; xdotool key F4; sleep 2
xdotool mousemove 900 400 click 1; xdotool type "W"; sleep 0.5
xdotool mousemove 230 110 click 1; sleep 0.5                                   # focus về danh sách file
xdotool key ctrl+w; sleep 2
alive || fail "Ctrl+W ngoài editor đóng cửa sổ khi editor còn chữ chưa lưu"
dismiss
xdotool mousemove 900 400 click 1; sleep 0.3; save
xdotool key ctrl+w; sleep 1                                                    # đóng tab cuối (sạch): ẩn khung
xdotool mousemove 230 110 click 1; sleep 1; xdotool key F4; sleep 2           # khung hiện lại
xdotool mousemove 900 400 click 1; xdotool type "Z"; sleep 0.5; save
has Z || fail "sau khi đóng hết tab, F4 không mở lại được khung"

# --- đa con trỏ (TL-24): Ctrl+D hai lần chọn 3 "foo", gõ thay cả ba, Ctrl+Z hoàn tác một bước ---
hasm() { grep -q -- "$1" "$T/data/m.txt"; }
xdotool mousemove 230 110 click 1; sleep 0.5; xdotool key Right; sleep 0.3; xdotool key Right; sleep 0.3; xdotool key F4; sleep 2   # m.txt: tab mới
xdotool mousemove 900 400 click 1; sleep 0.3; xdotool key ctrl+Home; sleep 0.3
xdotool key ctrl+d; sleep 0.3; xdotool key ctrl+d; sleep 0.3; xdotool key ctrl+d; sleep 0.3   # từ dưới con trỏ, rồi 2 lần xuất hiện kế
xdotool type "Q"; sleep 0.5; save
hasm 'Q bar Q baz Q' || fail "Ctrl+D x3 rồi gõ Q không thay cả 3 chỗ (Ctrl+D bị cửa sổ cướp?)"
xdotool key ctrl+z; sleep 0.5; save
hasm 'foo bar foo baz foo' || fail "Ctrl+Z không hoàn tác cả 3 chỗ trong một bước"
xdotool key ctrl+d; sleep 0.3; xdotool key ctrl+d; sleep 0.3; xdotool key Escape; sleep 0.3   # Esc về một con trỏ
xdotool type "Z"; sleep 0.3; save
[ "$(grep -o Z "$T/data/m.txt" | wc -l)" = 1 ] || fail "Esc không về một con trỏ (Z gõ ra nhiều chỗ)"
alive || fail "app thoát sau đa con trỏ (Ctrl+D lên Add Bookmark?)"
# Ctrl+F khi có con trỏ phụ thu về một con trỏ (không để caret phụ vẽ mà không nhận phím)
xdotool key ctrl+d; sleep 0.3; xdotool key ctrl+d; sleep 0.3; xdotool key ctrl+f; sleep 0.5; xdotool key Escape; sleep 0.3
xdotool type "Y"; sleep 0.3; save
[ "$(grep -o Y "$T/data/m.txt" | wc -l)" -le 1 ] || fail "Ctrl+F không thu con trỏ phụ về một"
xdotool key ctrl+shift+m; sleep 1                                               # minimap bật/tắt không làm hỏng gì
xdotool key ctrl+shift+m; sleep 0.5

cleanup
echo "OK e2e-editor"
