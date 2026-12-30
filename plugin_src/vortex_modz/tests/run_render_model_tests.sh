#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
OUT="${TMPDIR:-/tmp}/vortex-render-model-test"
cc -std=c11 -Wall -Wextra -Werror \
  -I"$ROOT/source/include" \
  "$ROOT/source/menu.c" \
  "$ROOT/source/render.c" \
  "$ROOT/source/gta_ui.c" \
  "$ROOT/tests/render_model_test.c" \
  -o "$OUT"
"$OUT"
rm -f "$OUT"
