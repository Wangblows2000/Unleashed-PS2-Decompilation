#!/bin/sh
# Host test of the packed overlay pages: sh tests/mem/ovlpage_host.sh [DIR]   DIR: IMAGE.SH4 files with their PLAIN images as IMAGE.elf.bin
# (default build/overlays/img). DC_OVL_C=file: a mutation of dc_overlay.c
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
D=${1:-build/overlays/img}; C=${DC_OVL_C:-src/platform/dc_overlay.c}
awk '/^#define DC_OVL_(VA|MAXPG|L2KEY|MAGIC) /{print} /^typedef struct \{$/{f=1} f{print} /^} dc_ovl_hdr;/{exit}' src/platform/dc_overlay.h > build-mem/ovlhdr_body.inc
grep '^#define DC_OVL_MAGIC' src/platform/dc_overlay.h >> build-mem/ovlhdr_body.inc
awk '/^static uint32_t pg_sct\(/{f=1} /^static int ovl_fill\(/{f=0} /^int dc_overlay_page_submit\(/{f=1} /^\/\* registered before main/{exit} f{print}' "$C" > build-mem/ovlpage_body.inc
gcc -O2 -g -Wall -Wno-unused -fsanitize=address,undefined -Ibuild-mem tests/mem/ovlpage_host.c -o build-mem/ovlpage_host
n=0; for i in "$D"/*.SH4; do build-mem/ovlpage_host "$i" "${i%.SH4}.elf.bin"; n=$((n + 1)); done
echo "ovlpage_host: $n images: PASS"
