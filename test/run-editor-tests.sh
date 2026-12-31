#!/bin/bash
# Test editor nhúng cho verify.sh: test C (Xvfb riêng) + e2e. Cần build trước (_docker/build.sh super_file).
set -eu
S=$(cd "$(dirname "$0")/.." && pwd)
D=96
Xvfb :$D -screen 0 1280x800x24 >/dev/null 2>&1 & XPID=$!
trap 'kill $XPID 2>/dev/null || true' EXIT
sleep 2
docker run --rm -u "$(id -u):$(id -g)" -e HOME=/tmp/home -e DISPLAY=:$D \
  -v /tmp/.X11-unix:/tmp/.X11-unix -v "$S:$S" -v build-work:/work -w "$S" builder-linux:22.04 \
  /work/super_file/build/test/test-super-files-editor-pane
# theme tối: nền/chữ editor phải theo scheme (GTK_THEME=Adwaita:dark)
docker run --rm -u "$(id -u):$(id -g)" -e HOME=/tmp/home -e DISPLAY=:$D -e GTK_THEME=Adwaita:dark \
  -v /tmp/.X11-unix:/tmp/.X11-unix -v "$S:$S" -v build-work:/work -w "$S" builder-linux:22.04 \
  /work/super_file/build/test/test-super-files-editor-pane-dark -p /editor-pane/dark-scheme
[ "${1:-}" = unit ] || bash "$S/test/e2e-editor.sh"
