#!/usr/bin/env bash
# Quake2CTR.elf -> Quake2CTR.cia with the HOME menu banner and icon in this folder.
# Needs smdhtool (devkitPro 3dstools) and makerom (github.com/3DSGuy/Project_CTR); MAKEROM=<path> if it is not on the PATH.
set -euo pipefail
cd "$(dirname "$0")/.."
smdh=$(mktemp); trap 'rm -f "$smdh"' EXIT
smdhtool --create "Quake2CTR" "Quake II" "MasterFeizz" cia/icon.png "$smdh"
"${MAKEROM:-makerom}" -f cia -o Quake2CTR.cia -elf Quake2CTR.elf -rsf cia/quake2ctr.rsf -icon "$smdh" -banner cia/banner.bnr -exefslogo -target t
perl cia/check.pl Quake2CTR.cia cia/banner.bnr "$smdh" 000400000F7E0500
