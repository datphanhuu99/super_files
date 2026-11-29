#!/usr/bin/python3
"""Save a remote machine so SSH and SFTP no longer ask for its password.

Installs the user's SSH public key on the server (asks for the password
once, via ssh-copy-id) and adds the server to the sidebar bookmarks.
No password is ever stored.
"""

import os
import shlex
import subprocess
import sys
from pathlib import Path
from urllib.parse import quote, unquote, urlsplit

KEY_NAMES = ("id_ed25519", "id_ecdsa", "id_rsa")


def parse_host(uri):
    location = urlsplit(uri)
    host = location.hostname
    port = location.port
    user = unquote(location.username or "", errors="strict")
    if (location.scheme != "sftp" or not host or host.startswith("-")
            or any(c.isspace() or ord(c) < 32 for c in host)
            or location.password is not None
            or user.startswith("-") or any(c in user for c in "@:/\0") or port == 0):
        raise ValueError("Invalid SFTP location")
    return user, host, port


def find_or_create_key(ssh_dir):
    for name in KEY_NAMES:
        if (ssh_dir / (name + ".pub")).is_file() and (ssh_dir / name).is_file():
            return ssh_dir / name
    ssh_dir.mkdir(mode=0o700, parents=True, exist_ok=True)
    key = ssh_dir / "id_ed25519"
    print("Tạo SSH key mới: {}".format(key))
    subprocess.run(["ssh-keygen", "-q", "-t", "ed25519", "-N", "",
                    "-C", "super-files", "-f", str(key)], check=True)
    return key


def copy_id_command(key, user, host, port):
    command = ["ssh-copy-id", "-i", str(key) + ".pub"]
    if port is not None:
        command.extend(["-p", str(port)])
    command.extend(["--", "{}@{}".format(user, host) if user else host])
    return command


def bookmark_line(user, host, port):
    netloc = (quote(user, safe="") + "@" if user else "") + host
    if port is not None:
        netloc += ":{}".format(port)
    label = ("{}@{}".format(user, host) if user else host)
    return "sftp://{}/ {}".format(netloc, label)


def add_bookmark(bookmarks, line):
    uri = line.split(" ", 1)[0]
    existing = bookmarks.read_text().splitlines() if bookmarks.exists() else []
    if any(entry.split(" ", 1)[0] == uri for entry in existing):
        return False
    bookmarks.parent.mkdir(parents=True, exist_ok=True)
    with bookmarks.open("a") as handle:
        if existing and not bookmarks.read_text().endswith("\n"):
            handle.write("\n")
        handle.write(line + "\n")
    return True


def setup(uri):
    user, host, port = parse_host(uri)
    home = Path.home()
    key = find_or_create_key(home / ".ssh")
    print("Nhập mật khẩu của {} một lần để lưu máy này.".format(host))
    if subprocess.run(copy_id_command(key, user, host, port)).returncode != 0:
        print("Không lưu được máy: ssh-copy-id thất bại.")
        return 1
    bookmarks = Path(os.environ.get("XDG_CONFIG_HOME") or home / ".config") / "gtk-3.0" / "bookmarks"
    if add_bookmark(bookmarks, bookmark_line(user, host, port)):
        print("Đã thêm {} vào sidebar.".format(host))
    print("Xong. Lần sau SSH/SFTP tới {} sẽ không hỏi mật khẩu.".format(host))
    return 0


def main():
    is_setup = len(sys.argv) == 3 and sys.argv[1] == "--setup"
    if len(sys.argv) != 2 and not is_setup:
        print("Usage: super-files-ssh-save-host.py SFTP_URI", file=sys.stderr)
        return 1
    try:
        parse_host(sys.argv[-1])
    except (ValueError, UnicodeError):
        print("Cannot save host: invalid SFTP location.", file=sys.stderr)
        return 1
    if is_setup:
        try:
            status = setup(sys.argv[-1])
        except (OSError, subprocess.CalledProcessError) as error:
            print("Lỗi: {}".format(error))
            status = 1
        if sys.stdin.isatty():
            input("Nhấn Enter để đóng...")
        return status
    from gi.repository import Gio, GLib
    arguments = [sys.executable, os.path.abspath(__file__), "--setup", sys.argv[-1]]
    command = " ".join(shlex.quote(a) for a in arguments).replace("%", "%%")
    try:
        Gio.AppInfo.create_from_commandline(
            command, None, Gio.AppInfoCreateFlags.NEEDS_TERMINAL).launch([], None)
    except GLib.Error as error:
        print("Cannot open terminal: {}".format(error.message), file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
