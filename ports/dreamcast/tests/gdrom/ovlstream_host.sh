#!/bin/sh
# Host test of the overlay table reader: sh tests/gdrom/ovlstream_host.sh   (DC_OVL_C=file: a mutation)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
awk '/^static uint32_t keep;/{f=1} f{print} f&&/^}/{exit}' "${DC_OVL_C:-src/platform/dc_overlay.c}" > build-mem/ovlstream_body.inc
grep -q '^static int stream' build-mem/ovlstream_body.inc
gcc -O1 -g -Wall -fsanitize=address,undefined -Ibuild-mem tests/gdrom/ovlstream_host.c -o build-mem/ovlstream_host
build-mem/ovlstream_host
