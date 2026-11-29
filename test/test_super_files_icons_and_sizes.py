"""Settings persistence and UI contracts for custom icons and folder sizes."""

import ast
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest
import xml.etree.ElementTree as ET


ROOT = Path(__file__).resolve().parents[1]


class IconAndSizeSettingsTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.directory = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.directory.cleanup)
        cls.schemas = Path(cls.directory.name) / "schemas"
        cls.schemas.mkdir()
        shutil.copy(ROOT / "libsuper-files-private/org.superfiles.gschema.xml", cls.schemas)
        subprocess.run(["glib-compile-schemas", "--strict", str(cls.schemas)], check=True)

    def setUp(self):
        self.config = tempfile.TemporaryDirectory()
        self.addCleanup(self.config.cleanup)
        self.env = {**os.environ, "GSETTINGS_SCHEMA_DIR": str(self.schemas),
                    "GSETTINGS_BACKEND": "keyfile", "XDG_CONFIG_HOME": self.config.name}

    def settings(self, command, key, *values):
        result = subprocess.run(
            ["gsettings", command, "org.superfiles.preferences", key, *values],
            env=self.env, capture_output=True, text=True,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        return result.stdout.strip()

    def test_folder_size_toggle_defaults_off_and_survives_new_process(self):
        self.assertEqual(self.settings("get", "show-folder-sizes"), "false")
        self.settings("set", "show-folder-sizes", "true")
        self.assertEqual(self.settings("get", "show-folder-sizes"), "true")
        self.settings("reset", "show-folder-sizes")
        self.assertEqual(self.settings("get", "show-folder-sizes"), "false")

    def test_sidebar_icons_preserve_uri_and_image_path_across_processes(self):
        overrides = {"file:///tmp/My%20Folder": "/tmp/a 'quoted' icon.png",
                     "sftp://example.com/work": "folder-important-symbolic"}
        self.settings("set", "sidebar-custom-icons", repr(overrides))
        self.assertEqual(ast.literal_eval(self.settings("get", "sidebar-custom-icons")), overrides)
        del overrides["file:///tmp/My%20Folder"]
        self.settings("set", "sidebar-custom-icons", repr(overrides))
        self.assertEqual(ast.literal_eval(self.settings("get", "sidebar-custom-icons")), overrides)
        self.settings("reset", "sidebar-custom-icons")
        self.assertEqual(self.settings("get", "sidebar-custom-icons"), "@a{ss} {}")


class IconAndSizeMenuTest(unittest.TestCase):
    def ui(self, name):
        return ET.parse(ROOT / "gresources" / name).getroot()

    def test_sidebar_and_file_selection_offer_change_and_reset(self):
        for name in ("super-files-places-sidebar-ui.xml", "super-files-directory-view-ui.xml"):
            popup = self.ui(name).find("popup[@name='selection']")
            actions = {item.get("action") for item in popup.iter("menuitem")}
            self.assertTrue({"Change Icon", "Reset Icon"}.issubset(actions), name)

    def test_view_menu_exposes_folder_size_toggle(self):
        root = self.ui("super-files-directory-view-ui.xml")
        self.assertIsNotNone(root.find(".//menu[@action='View']//menuitem[@action='Show Folder Sizes']"))


if __name__ == "__main__":
    unittest.main()
