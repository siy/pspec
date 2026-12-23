#!/bin/sh
# Installs the pspec command for this user, without Java:
#   curl -fsSL https://raw.githubusercontent.com/siy/pspec/main/install.sh | sh
# PSPEC_DIR says where (default ~/.local/bin); PSPEC_FROM says from where (default the latest release).
set -eu

from=${PSPEC_FROM:-https://github.com/siy/pspec/releases/latest/download}
dir=${PSPEC_DIR:-$HOME/.local/bin}

case "$(uname -s)" in
    Linux) os=linux ;;
    Darwin) os=macos ;;
    *) echo "There is no pspec for $(uname -s) here. For Windows, download pspec-windows-x64.exe from the releases page." >&2; exit 1 ;;
esac
case "$(uname -m)" in
    x86_64 | amd64) cpu=x64 ;;
    arm64 | aarch64) cpu=arm64 ;;
    *) echo "There is no pspec for the processor $(uname -m)." >&2; exit 1 ;;
esac

name=pspec-$os-$cpu
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

curl -fsSL "$from/$name" -o "$work/$name"
curl -fsSL "$from/$name.sha256" -o "$work/$name.sha256"
if command -v sha256sum >/dev/null; then sum=$(sha256sum "$work/$name"); else sum=$(shasum -a 256 "$work/$name"); fi
if [ "${sum%% *}" != "$(cut -d ' ' -f 1 "$work/$name.sha256")" ]; then
    echo "The download is damaged: its checksum is wrong. Nothing was installed." >&2
    exit 1
fi

chmod +x "$work/$name"
"$work/$name" version >/dev/null
mkdir -p "$dir"
mv "$work/$name" "$dir/pspec"
echo "Installed $("$dir/pspec" version) in $dir"
case ":$PATH:" in
    *":$dir:"*) ;;
    *) echo "$dir is not on your PATH. Add it, for example: export PATH=\"$dir:\$PATH\"" ;;
esac
