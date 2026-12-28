#!/bin/sh
# Host test of the drive's queue: sh tests/gdrom/dischold_host.sh   (DC_DISC_C=file: a mutation)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
C=${DC_DISC_C:-src/platform/dc_disc.c}
{ grep '^#define DC_DISC_\(NEXT\|LATE\|ROW\) ' src/platform/dc_disc.h
  awk '/^static int g_run;/{f=1} f{print} /^static dc_disc_req .q_take/{t=1} t&&/^}/{exit}' "$C"
  awk '/^int dc_disc_submit\(/{f=1} f{print} f&&/^}/{exit}' "$C"
  grep '^int dc_disc_music' "$C"
  awk '/^void dc_disc_hold\(/{f=1} f{print} f&&/^}/{exit}' "$C"; } > build-mem/dischold_body.inc
gcc -O1 -g -Wall -Wno-address -Wno-pointer-to-int-cast -fsanitize=address,undefined -Ibuild-mem tests/gdrom/dischold_host.c -o build-mem/dischold_host
build-mem/dischold_host
