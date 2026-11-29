#!/usr/bin/python3
"""Open an SSH login shell in the directory identified by a Super Files SFTP URI."""

import os
import shlex
import sys
from urllib.parse import unquote, urlsplit


def ssh_arguments(uri):
    location = urlsplit(uri)
    host = location.hostname
    port = location.port
    user = unquote(location.username or "", errors="strict")
    path = unquote(location.path or "/", errors="strict")

    if (location.scheme != "sftp" or not host or host.startswith("-")
            or any(c.isspace() or ord(c) < 32 for c in host)
            or location.password is not None or location.query or location.fragment
            or not path.startswith("/") or "\0" in path or "\0" in user
            or port == 0):
        raise ValueError("Invalid SFTP location")

    arguments = ["ssh", "-t"]
    if port is not None:
        arguments.extend(["-p", str(port)])
    if user:
        arguments.extend(["-l", user])
    arguments.extend([
        "--", host,
        'cd -- {} && exec "${{SHELL:-/bin/sh}}" -l'.format(shlex.quote(path)),
    ])
    return arguments


def main():
    connect = len(sys.argv) == 3 and sys.argv[1] == "--connect"
    if len(sys.argv) != 2 and not connect:
        print("Usage: super-files-ssh-terminal.py SFTP_URI", file=sys.stderr)
        return 1
    try:
        arguments = ssh_arguments(sys.argv[-1])
    except (ValueError, UnicodeError):
        # Do not echo a URI: it could contain credentials.
        print("Cannot open SSH terminal: invalid SFTP location.", file=sys.stderr)
        return 1
    try:
        if connect:
            os.execvp(arguments[0], arguments)
        else:
            try:
                from gi.repository import Gio, GLib
            except ImportError:
                print("Cannot open terminal: install Python 3 PyGObject (python3-gi).", file=sys.stderr)
                return 1
            try:
                app = Gio.AppInfo.create_from_commandline(
                    terminal_command(sys.argv[-1]), None,
                    Gio.AppInfoCreateFlags.NEEDS_TERMINAL,
                )
                app.launch([], None)
            except GLib.Error as error:
                print("Cannot open SSH terminal: {}".format(error.message), file=sys.stderr)
                return 1
            return 0
    except OSError as error:
        print("Cannot start SSH: {}".format(error.strerror), file=sys.stderr)
        return 1


def terminal_command(uri):
    # GAppInfo interprets desktop field codes even inside quoted arguments.
    # Escape every percent at that boundary, including those in the helper path.
    arguments = [sys.executable, os.path.abspath(__file__), "--connect", uri]
    return " ".join(shlex.quote(arg) for arg in arguments).replace("%", "%%")


if __name__ == "__main__":
    sys.exit(main())
