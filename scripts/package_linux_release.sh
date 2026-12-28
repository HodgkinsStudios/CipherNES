#!/usr/bin/env bash
# Package an existing Linux x86-64 build without modifying the source tree.
set -euo pipefail
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
BIN="$(realpath "${1:-$ROOT/build/ubuntu/bin/CipherNES}")"
DEST="$(realpath -m "${2:-$ROOT/dist}")"
VERSION="$(cat "$ROOT/VERSION")"
[[ "$VERSION" =~ ^[0-9]+\.[0-9]+(\.[0-9]+){0,2}$ ]]
test -x "$BIN"
mkdir -p "$DEST"
NAME="CipherNES-v${VERSION}-linux-x86_64"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT
PKG="$WORK/$NAME"
mkdir -p "$PKG/docs" "$PKG/assets"
install -m 755 "$BIN" "$PKG/CipherNES"
cp "$ROOT/LICENSE" "$ROOT/THIRD_PARTY_NOTICES.md" "$ROOT/VERSION" "$ROOT/README.md" "$PKG/"
cp -a "$ROOT/docs/." "$PKG/docs/"
cp -a "$ROOT/assets/." "$PKG/assets/"
# Compiled-in logo pixels are source, not a runtime asset.
rm -f "$PKG/assets/brand/ciphernes_logo_pixels.h"
# Retain the diagnostic guide for local reproduction.
mkdir -p "$PKG/tests/accuracy"
cp "$ROOT/tests/accuracy/README.md" "$PKG/tests/accuracy/README.md"
cat > "$PKG/run_ciphernes.sh" <<'LAUNCH'
#!/usr/bin/env bash
set -euo pipefail
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
exec "$ROOT/CipherNES" "$@"
LAUNCH
chmod 755 "$PKG/run_ciphernes.sh"
cat > "$PKG/START_HERE.txt" <<INFO
CipherNES v${VERSION} — Linux x86-64

Install SDL2 and the optional GTK3 chooser runtime using your distribution's package manager.
On Ubuntu 24.04: sudo apt install libsdl2-2.0-0 zlib1g libcairo2 libgtk-3-0t64 libgdk-pixbuf-2.0-0 libwebp7 libarchive13t64 libxml2
Extract the archive, then run ./run_ciphernes.sh or ./CipherNES.
Home > Open ROM opens games; Home > Open NSF opens NSF/NSFe/NSF2 music.
Default user data: ~/.local/share/HodgkinsStudios/CipherNES/
Preferences > Firmware > Import Game Genie ROM imports an owner-supplied supported image.
No ROMs, music binaries or BIOS files are bundled.
If the executable requires newer system libraries, build from source on your distribution.
See docs/USER_GUIDE.md for details and docs/CHANGELOG.md for release notes.
INFO
(cd "$PKG" && sha256sum CipherNES > SHA256SUMS.txt)
rm -f "$DEST/$NAME.zip"
(cd "$WORK" && zip -qr "$DEST/$NAME.zip" "$NAME")
unzip -tq "$DEST/$NAME.zip"
