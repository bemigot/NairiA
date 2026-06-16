#!/bin/bash -eu
set -e

VERSION=5.0.0

TARGET=~/apps/thonny
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# create_launcher <python-exe> <thonny-exe> <uninstaller-path> <uninstall-cmd>
# Writes the .desktop launcher and an uninstaller. <uninstall-cmd> is the shell
# line that removes the install itself (e.g. `rm -rf ...` for the venv, or
# `pixi global uninstall thonny` for the Pixi tool). Used by both install paths.
create_launcher() {
  local PY="$1" THONNY_BIN="$2" UNINSTALLER="$3" UNINSTALL_CMD="$4"

  echo "Creating the launcher"
  mkdir -p ~/.local/share/applications
  local LAUNCHER=~/.local/share/applications/Thonny.desktop
  local SITE_PACKAGES
  SITE_PACKAGES=$("$PY" -c 'import sysconfig; print(sysconfig.get_paths()["purelib"])')
  echo "[Desktop Entry]" > "$LAUNCHER"
  echo "Type=Application" >> "$LAUNCHER"
  echo "Name=Thonny" >> "$LAUNCHER"
  echo "GenericName=Python IDE" >> "$LAUNCHER"
  echo "Exec=$PY -m thonny %F" >> "$LAUNCHER"
  echo "Comment=Python IDE for beginners" >> "$LAUNCHER"
  echo "Icon=$SITE_PACKAGES/thonny/res/thonny.png" >> "$LAUNCHER"
  echo "StartupWMClass=Thonny" >> "$LAUNCHER"
  echo "Terminal=false" >> "$LAUNCHER"
  echo "Categories=Development;IDE;" >> "$LAUNCHER"
  echo "Keywords=programming;education;" >> "$LAUNCHER"
  echo "MimeType=text/x-python;" >> "$LAUNCHER"
  echo "Actions=Edit;" >> "$LAUNCHER"
  echo "" >> "$LAUNCHER"
  echo "[Desktop Action Edit]" >> "$LAUNCHER"
  echo "Exec=$THONNY_BIN %F" >> "$LAUNCHER"
  echo "Name=Edit with Thonny" >> "$LAUNCHER"

  echo "Creating the uninstaller ($UNINSTALLER)"
  mkdir -p "$(dirname "$UNINSTALLER")"
  echo "#!/usr/bin/env bash" > "$UNINSTALLER"
  echo "$UNINSTALL_CMD" >> "$UNINSTALLER"
  echo "rm -f \"$LAUNCHER\"" >> "$UNINSTALLER"
  chmod +x "$UNINSTALLER"
}

if command -v pixi > /dev/null 2>&1; then
  # --- Pixi-enabled machine: install from the bundled manifest ---
  # Copies thonny/pixi.toml (next to this script) into a stable, repo-independent
  # location and runs `pixi install` there, so the environment survives moving or
  # deleting this checkout. conda-forge python ships tkinter (+tk), so no system
  # tk/venv packages are needed.
  SRC_MANIFEST="$SCRIPT_DIR/thonny/pixi.toml"
  INSTALL_DIR=~/.local/share/thonny
  echo "Pixi detected ($(pixi --version)); installing Thonny from $SRC_MANIFEST"

  mkdir -p "$INSTALL_DIR"
  cp "$SRC_MANIFEST" "$INSTALL_DIR/pixi.toml"
  pixi install --manifest-path "$INSTALL_DIR/pixi.toml"

  PREFIX="$INSTALL_DIR/.pixi/envs/default"
  if [[ ! -x "$PREFIX/bin/thonny" ]]; then
    echo "Pixi install did not produce $PREFIX/bin/thonny" >&2
    exit 1
  fi
  echo "Thonny installed into Pixi environment at $PREFIX"

  create_launcher "$PREFIX/bin/python" "$PREFIX/bin/thonny" \
    "$INSTALL_DIR/uninstall" "rm -rf \"$INSTALL_DIR\""
else
  PYVER="$(python3 -V 2>&1)"
  GOODVER="Python 3\.(9|10|11|12|13|14|15)\.*"
  if [[ "$PYVER" =~ $GOODVER ]]; then
    PYLOC="$(command -v python3 2>&1)"
    echo "This script will install Thonny into a venv related to your existing $PYVER ($PYLOC)."

    # Install non-pip dependencies
    if [[ -f /etc/debian_version ]]; then
      if ! dpkg -s python3-tk > /dev/null 2>&1; then
        echo "Going to install 'python3-tk' first"
        sudo apt-get install -y python3-tk
      fi
      if ! dpkg -s python3-venv > /dev/null 2>&1; then
        echo "Going to install 'python3-venv' first"
        sudo apt-get install -y python3-venv
      fi
    elif [[ -f /etc/redhat-release ]]; then
      if ! rpm -qa | grep -q '^python3-tkinter'; then
        echo "Going to install 'python3-tkinter' first"
        sudo yum install -y python3-tkinter
      fi
    elif [[ -f /etc/SuSE-release ]]; then # TODO: Legacy fallback; prefer /etc/os-release on modern SUSE/openSUSE
      if ! rpm -qa | grep -q '^python3-tkinter'; then
        echo "Going to install 'python3-tkinter' first"
        sudo zypper install -y python3-tkinter
      fi
    elif [[ -f /etc/arch-release ]]; then
      if ! pacman -Qi tk > /dev/null 2>&1; then
        echo "Going to install 'tk' first"
        sudo pacman -S --noconfirm tk
      fi
    else
      echo "Can't determine your package manager, assuming Tkinter and venv are present."
    fi

    if [[ -d "$TARGET" ]]; then
      echo "Removing existing Thonny installation at $TARGET"
      rm -rf "$TARGET"
    fi

    echo "Creating virtual environment for Thonny"
    python3 -m venv "$TARGET"

    echo "Marking virtual environment as private to Thonny"
    echo ";Existence of this file indicates that Python in this directory is private for Thonny" > "${TARGET}/bin/thonny_python.ini"

    echo "Installing Thonny's extra dependencies"
    "$TARGET/bin/python3" -m pip install 'jedi==0.19.*' 'pyserial==3.5' 'pylint==4.0.*' 'docutils==0.22.*' 'mypy==1.19.*' 'asttokens==3.0.*' 'Send2Trash==2.1.*' 'esptool==5.2.*' 'paramiko==4.*' 'websockets==16.*' 'ptyprocess==0.7.*; sys_platform == "linux" or sys_platform == "darwin"' 'dbus-next==0.2.*; sys_platform == "linux"' 'adafruit_board_toolkit==1.1.*; sys_platform == "win32" or sys_platform == "darwin"'
    echo "Installing Thonny and its core dependencies"
    "$TARGET/bin/python3" -m pip install "thonny==${VERSION}"

    create_launcher "$TARGET/bin/python" "$TARGET/bin/thonny" \
      "$TARGET/bin/uninstall" "rm -rf \"$TARGET\""
  else
    echo "Can't install Thonny, as your system doesn't seem to have suitable Python interpreter."
    exit 1
  fi
fi
