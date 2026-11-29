"""Run with: python3 test/test_super_files_ssh_save_host.py"""

import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

HELPER = Path(__file__).resolve().parents[1] / "files/usr/share/super-files/actions/super-files-ssh-save-host.py"

FAKE = '#!{py}\nimport json, sys, os\nopen(os.environ["LOG"], "a").write(json.dumps([os.path.basename(sys.argv[0])] + sys.argv[1:]) + "\\n")\n{extra}sys.exit(int(os.environ.get("RC", "0")))\n'
KEYGEN_EXTRA = 'f = sys.argv[sys.argv.index("-f") + 1]\nopen(f, "w").close(); open(f + ".pub", "w").close()\n'


class SaveHostTest(unittest.TestCase):
    def run_setup(self, uri, rc=0, existing_key=None, bookmarks=None):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            bin_dir, home = d / "bin", d / "home"
            bin_dir.mkdir(); home.mkdir()
            log = d / "log"
            for name, extra in (("ssh-copy-id", ""), ("ssh-keygen", KEYGEN_EXTRA)):
                p = bin_dir / name
                p.write_text(FAKE.format(py=sys.executable, extra=extra))
                p.chmod(0o755)
            if existing_key:
                (home / ".ssh").mkdir()
                (home / ".ssh" / existing_key).touch()
                (home / ".ssh" / (existing_key + ".pub")).touch()
            bm = home / ".config" / "gtk-3.0" / "bookmarks"
            if bookmarks is not None:
                bm.parent.mkdir(parents=True)
                bm.write_text(bookmarks)
            result = subprocess.run(
                [sys.executable, str(HELPER), "--setup", uri],
                env={"PATH": str(bin_dir), "HOME": str(home), "LOG": str(log), "RC": str(rc)},
                stdin=subprocess.DEVNULL, capture_output=True, text=True)
            calls = [json.loads(l) for l in log.read_text().splitlines()] if log.exists() else []
            return result, calls, (bm.read_text() if bm.exists() else None), home

    def test_creates_key_copies_it_and_bookmarks(self):
        result, calls, bm, home = self.run_setup("sftp://dat@10.0.0.5:2222/home/dat")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(calls[0][0], "ssh-keygen")
        key = str(home / ".ssh" / "id_ed25519")
        self.assertEqual(calls[1], ["ssh-copy-id", "-i", key + ".pub", "-p", "2222", "--", "dat@10.0.0.5"])
        self.assertEqual(bm, "sftp://dat@10.0.0.5:2222/ dat@10.0.0.5\n")

    def test_reuses_existing_key_and_no_duplicate_bookmark(self):
        result, calls, bm, home = self.run_setup(
            "sftp://server/x", existing_key="id_rsa", bookmarks="file:///tmp Tmp\nsftp://server/ server")
        self.assertEqual(result.returncode, 0)
        self.assertEqual(calls, [["ssh-copy-id", "-i", str(home / ".ssh/id_rsa.pub"), "--", "server"]])
        self.assertEqual(bm, "file:///tmp Tmp\nsftp://server/ server")

    def test_appends_bookmark_after_missing_newline(self):
        _, _, bm, _ = self.run_setup("sftp://a@h/", existing_key="id_ed25519", bookmarks="file:///tmp Tmp")
        self.assertEqual(bm, "file:///tmp Tmp\nsftp://a@h/ a@h\n")

    def test_failed_copy_does_not_bookmark(self):
        result, _, bm, _ = self.run_setup("sftp://h/", rc=1, existing_key="id_ed25519")
        self.assertEqual(result.returncode, 1)
        self.assertIsNone(bm)

    def test_rejects_bad_uris(self):
        for uri in ("ftp://h/", "sftp://-oProxyCommand=x/", "sftp://u:pw@h/", "sftp://-x@h/"):
            result, calls, _, _ = self.run_setup(uri)
            self.assertEqual(result.returncode, 1, uri)
            self.assertEqual(calls, [], uri)
            self.assertNotIn("pw", result.stderr)


if __name__ == "__main__":
    unittest.main()
