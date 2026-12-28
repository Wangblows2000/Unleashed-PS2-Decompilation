#!/bin/sh
# Auto frame skip against the game's vblank wait: dc_fskip_flip and its wrap taken from src/pvr/dc_gfx_policy.c, a clock of its own
set -e
cd "$(dirname "$0")/../.."
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
sed -n '/^#define FS_AUTO_TARGET_US/,/^static inline .*disp_draw(/p' src/pvr/dc_gfx_policy.c | sed '$d' > "$T/fs.inc"
grep -q '__wrap_func_00500E10' "$T/fs.inc" && grep -q '^int dc_fskip_flip' "$T/fs.inc"
cc -O1 -Wall -I"$T" tests/pvr/test_fskip_auto.c -o "$T/t"
"$T/t"
