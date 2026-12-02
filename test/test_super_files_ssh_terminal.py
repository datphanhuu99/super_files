"""Run with: python3 -m unittest discover -s test -p 'test_super_files_ssh_terminal.py'."""

import json
import configparser
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import runpy
from urllib.parse import quote

try:
    from gi.repository import Gio, GLib
except ImportError:
    Gio = GLib = None


HELPER = Path(__file__).resolve().parents[1] / "files/usr/share/super-files/actions/super-files-ssh-terminal.py"


class SshTerminalTest(unittest.TestCase):
    def invoke(self, uri):
        with tempfile.TemporaryDirectory() as directory:
            ssh = Path(directory) / "ssh"
            ssh.write_text('#!' + sys.executable + '\nimport json, sys\nprint(json.dumps(sys.argv[1:]))\n')
            ssh.chmod(0o755)
            return subprocess.run(
                [sys.executable, str(HELPER), "--connect", uri],
                env={**os.environ, "PATH": directory},
                capture_output=True, text=True,
            )

    def arguments(self, uri):
        result = self.invoke(uri)
        self.assertEqual(result.returncode, 0, result.stderr)
        return json.loads(result.stdout)

    def test_connects_to_server_and_changes_directory(self):
        args = self.arguments("sftp://alice@example.com:2222/home/alice/My%20Project")
        self.assertEqual(args[:-1], ["-t", "-p", "2222", "-l", "alice", "--", "example.com"])
        self.assertTrue(args[-1].startswith("cd -- '/home/alice/My Project' && exec "))

    def test_preserves_ssh_config_defaults_and_ipv6(self):
        args = self.arguments("sftp://[2001:db8::1]/")
        self.assertEqual(args[:-1], ["-t", "--", "2001:db8::1"])
        self.assertTrue(args[-1].startswith("cd -- / && exec "))

    def test_decodes_username(self):
        args = self.arguments("sftp://alice%40team@example.com/work")
        self.assertEqual(args[args.index("-l") + 1], "alice@team")

    def test_remote_path_is_literal_shell_data(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "a 'quote'; $(touch INJECTED); `touch ALSO_INJECTED`"
            path.mkdir()
            args = self.arguments("sftp://example.com" + quote(str(path)))
            # Execute the actual remote command locally, with a harmless login shell.
            result = subprocess.run(
                ["/bin/sh", "-c", args[-1]], cwd=directory,
                env={**os.environ, "SHELL": "/bin/true"}, capture_output=True,
            )
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertFalse((Path(directory) / "INJECTED").exists())
            self.assertFalse((Path(directory) / "ALSO_INJECTED").exists())

    def test_rejects_invalid_or_unsafe_uris(self):
        for uri in (
            "file:///tmp", "sftp:///tmp", "sftp://-oProxyCommand=bad/tmp",
            "sftp://host:99999/tmp", "sftp://host:bad/tmp",
            "sftp://host/path%00bad", "sftp://host/path?query", "sftp://host/path#fragment",
            "sftp://alice:secret@host/path",
        ):
            with self.subTest(uri=uri):
                result = self.invoke(uri)
                self.assertNotEqual(result.returncode, 0)
                self.assertEqual(result.stdout, "")
                self.assertNotIn("secret", result.stderr)

    @unittest.skipIf(Gio is None, "PyGObject is required to check Super Files URI expansion")
    def test_super_files_uri_survives_action_command_parsing(self):
        uri = Gio.File.new_for_uri("sftp://alice@host/a%27b%22c%20$HOME%5Ctest").get_uri()
        for name in ("ssh-terminal-here", "ssh-terminal-folder"):
            config = configparser.ConfigParser(interpolation=None)
            config.read(HELPER.parent / (name + ".super_files_action"))
            action = config["Super Files Action"]
            self.assertEqual(action["Terminal"], "false")
            quote_char = {"double": '"', "single": "'", "": ""}[action.get("Quote", "")]
            command = action["Exec"][1:-1].replace("%U", quote_char + uri + quote_char)
            ok, argv = GLib.shell_parse_argv(command)
            self.assertTrue(ok)
            self.assertEqual(argv, ["super-files-ssh-terminal.py", uri])

    @unittest.skipIf(Gio is None, "PyGObject is required to check desktop field codes")
    def test_gio_terminal_command_preserves_percent_encoded_uri(self):
        helper = runpy.run_path(str(HELPER))
        uri = "sftp://alice@host/My%20Project/%25name/a%27b"
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "arguments.json"
            ssh = Path(directory) / "ssh"
            ssh.write_text('#!' + sys.executable + '\nimport json, sys\n'
                           + 'with open(' + repr(str(output)) + ', "w") as f:\n'
                           + '    json.dump(sys.argv[1:], f)\n')
            ssh.chmod(0o755)
            command = helper["terminal_command"](uri)
            # Exercise the real desktop Exec parser without opening a GUI terminal.
            app = Gio.AppInfo.create_from_commandline(command, None, Gio.AppInfoCreateFlags.NONE)
            context = Gio.AppLaunchContext()
            context.setenv("PATH", directory)
            app.launch([], context)
            import time
            deadline = time.monotonic() + 5
            while not output.exists() and time.monotonic() < deadline:
                time.sleep(0.02)
            self.assertTrue(output.exists(), "SSH helper was not launched by GIO")
            args = json.loads(output.read_text())
            self.assertEqual(args, helper["ssh_arguments"](uri)[1:])


if __name__ == "__main__":
    unittest.main()
