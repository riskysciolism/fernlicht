#!/usr/bin/env bash
# Rebuilds the data of a scene from its C++ geometry. Needs g++ and, for the light, python3.
#
#   tools/scene.sh kueste           geometry only -> scenes/kueste/scene.json (seconds)
#   tools/scene.sh kueste --light   geometry and light volume -> also light.png (10 to 30 minutes, uses all cores; the outpost takes seconds)
#
# Lamp numbers link scene.json and light.png. After adding, removing or moving lamps always use --light.
set -euo pipefail
cd "$(dirname "$0")/.."

id="${1:-}"
if [[ ! -f "tools/geometry/$id.cpp" ]]; then
  echo "usage: tools/scene.sh <schacht|kueste|outpost> [--light]" >&2
  exit 1
fi

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
# no -march=native or -ffast-math: the same source has to give the same scene everywhere
flags=(-std=c++17 -O3 -pthread -DSCENE_FILE="\"$id.cpp\"")
mkdir -p "scenes/$id"

g++ "${flags[@]}" tools/geometry/export.cpp -o "$work/export"
"$work/export" "scenes/$id/scene.json"

if [[ "${2:-}" == "--light" ]]; then
  g++ "${flags[@]}" tools/geometry/bake.cpp -o "$work/bake"
  "$work/bake" "$work/light.rgb" | tee "$work/log"
  width="$(sed -n 's/^\([0-9]\+\) [0-9]\+$/\1/p' "$work/log" | head -1)"
  python3 tools/pack.py "$work/light.rgb" "$width" "scenes/$id/light.png"
fi
