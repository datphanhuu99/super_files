#!/usr/bin/env bash
# Build Super Files trong Docker, xuất file ra docker/dist/, rồi tự dọn dẹp.
set -euo pipefail
cd "$(dirname "$0")/.."
TAG="super-files-build:$$"
CID=""
cleanup() {
  [ -n "$CID" ] && docker rm -f "$CID" >/dev/null 2>&1 || true
  docker rmi -f "$TAG" >/dev/null 2>&1 || true
}
trap cleanup EXIT
docker build -f docker/Dockerfile -t "$TAG" .
mkdir -p docker/dist
CID=$(docker create "$TAG")
docker cp "$CID:/out/super-files.tar.gz" docker/dist/
echo "Xong: docker/dist/super-files.tar.gz"
