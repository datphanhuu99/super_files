FROM ubuntu:22.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
      git ca-certificates ninja-build pkg-config python3-pip gettext itstool desktop-file-utils \
      gobject-introspection libgtk-3-dev libgtksourceview-4-dev libgail-3-dev libglib2.0-dev \
      libgirepository1.0-dev libjson-glib-dev libcinnamon-desktop-dev libxapp-dev \
      libx11-dev libpango1.0-dev libatk1.0-dev libexif-dev libexempi-dev \
      libgsf-1-dev libpolkit-gobject-1-dev python3-gi \
 && pip3 install --no-cache-dir 'meson>=0.64' \
 && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY . /src
RUN meson setup /build -Dvideo_preview=false --prefix=/usr \
 && ninja -C /build \
 && DESTDIR=/out/root meson install -C /build \
 && git clone -q --depth 1 --branch 1.1.2 https://github.com/xapp-project/xapp-symbolic-icons /xsi \
 && meson setup /xsi/build /xsi --prefix=/usr \
 && DESTDIR=/out/root meson install -C /xsi/build \
 && tar -C /out/root -czf /out/super-files.tar.gz .
