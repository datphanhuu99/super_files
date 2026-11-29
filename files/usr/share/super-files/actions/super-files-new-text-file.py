#!/usr/bin/python3
"""Ask for a name and create an empty .txt file in the folder given by a Super Files URI."""

import sys

import gi
gi.require_version("Gtk", "3.0")
from gi.repository import Gio, GLib, Gtk

DEFAULT_NAME = "New Text File.txt"


def normalize_name(name):
    name = name.strip()
    if not name or name in (".", "..") or "/" in name or "\0" in name:
        raise ValueError("Tên file không hợp lệ.")
    if not name.lower().endswith(".txt"):
        name += ".txt"
    return name


def create_text_file(uri, name):
    child = Gio.File.new_for_commandline_arg(uri).get_child(normalize_name(name))
    child.create(Gio.FileCreateFlags.NONE, None).close(None)
    return child


def ask_name(current):
    dialog = Gtk.Dialog(title="Tạo file văn bản", modal=True)
    dialog.add_buttons("Hủy", Gtk.ResponseType.CANCEL, "Tạo", Gtk.ResponseType.OK)
    dialog.set_default_response(Gtk.ResponseType.OK)
    box = dialog.get_content_area()
    box.set_border_width(12)
    box.set_spacing(6)
    box.add(Gtk.Label(label="Tên file:", xalign=0))
    entry = Gtk.Entry(text=current, activates_default=True, width_chars=40)
    box.add(entry)
    dialog.show_all()
    stem_end = current.lower().rfind(".txt")
    entry.grab_focus()
    entry.select_region(0, stem_end if stem_end > 0 else -1)
    response = dialog.run()
    name = entry.get_text()
    dialog.destroy()
    return name if response == Gtk.ResponseType.OK else None


def show_error(message):
    dialog = Gtk.MessageDialog(message_type=Gtk.MessageType.ERROR,
                               buttons=Gtk.ButtonsType.OK, text=message)
    dialog.run()
    dialog.destroy()


def main():
    if len(sys.argv) != 2:
        print("Usage: super-files-new-text-file.py FOLDER_URI", file=sys.stderr)
        return 1
    name = DEFAULT_NAME
    while True:
        name = ask_name(name)
        if name is None:
            return 0
        try:
            create_text_file(sys.argv[1], name)
            return 0
        except ValueError as error:
            show_error(str(error))
        except GLib.Error as error:
            if error.matches(Gio.io_error_quark(), Gio.IOErrorEnum.EXISTS):
                show_error("File \"{}\" đã tồn tại.".format(normalize_name(name)))
            else:
                show_error("Không tạo được file: {}".format(error.message))


if __name__ == "__main__":
    sys.exit(main())
