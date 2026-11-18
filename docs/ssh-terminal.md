# SSH terminal from an SFTP folder

Right-click the background of an SFTP folder, or a single subfolder, and
choose **Open SSH Terminal Here**. The action opens the system's default terminal,
connects with OpenSSH, changes to that directory on the server, and starts
a login shell. The server's shell must support POSIX shell syntax.

The connection uses the username and port in the SFTP address. When omitted,
OpenSSH uses its usual defaults and `~/.ssh/config`. Password prompts, SSH
keys, agents and host-key confirmation are handled by OpenSSH. This action
does not save credentials or reuse the SFTP password stored by GVfs.

The action requires `ssh`, Python 3 with PyGObject (`python3-gi` on Debian/Ubuntu),
and a terminal supported by GIO. It appears
only in SFTP locations, for the background or one selected directory.
The existing **Open in Terminal** action is unchanged.

## Install without rebuilding Nemo

From the repository root, copy the helper and both actions into the user's
Nemo actions directory:

```sh
mkdir -p ~/.local/share/nemo/actions
install -m 755 files/usr/share/nemo/actions/nemo-ssh-terminal.py ~/.local/share/nemo/actions/
install -m 644 files/usr/share/nemo/actions/ssh-terminal-here.nemo_action files/usr/share/nemo/actions/ssh-terminal-folder.nemo_action ~/.local/share/nemo/actions/
```

For a custom `XDG_DATA_HOME`, use `$XDG_DATA_HOME/nemo/actions` instead.
Nemo normally detects new actions automatically. If the action is absent,
check **Edit → Plugins → Actions** and enable it.

Normal package installation includes these files through `files/meson.build`.

## Verification

```sh
/usr/bin/python3 -m unittest discover -s test -p test_nemo_ssh_terminal.py
```

PyGObject enables the additional GIO/GLib URI expansion test. The remaining
tests use a temporary SSH executable and make no network connections.

For a desktop smoke test, connect to an SFTP folder, invoke the action from
the background and from a selected subfolder, then run `hostname` and `pwd`
in the new terminal. Repeat with a non-default SSH port and a directory
containing spaces or apostrophes.
