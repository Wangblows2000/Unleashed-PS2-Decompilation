#!/bin/sh
# Host check of gs_pvr.c hdr_words against KOS's pvr_poly_compile (its source).  sh tests/pvr/hdr_words.sh
set -e
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1
D=$KOS_BASE/kernel/arch/dreamcast; mkdir -p build; T=$(mktemp -d build/hdr_words.XXXXXX); trap 'rm -rf $T' EXIT
sed -n '/^typedef struct { uint32_t list, src, dst, zcmp/,/^}$/p' src/pvr/gs_pvr.c > $T/hdr_words.inc
# the KOS types and the compile, without the kernel's headers
{ echo '#include <stdbool.h>'; echo '#include <stddef.h>'; echo '#define assert_msg(a, b) ((void)0)'
  echo '#define dcache_alloc_line_with_value(d, v) ((d)->cmd = (v))'
  sed -n '1,$p' $D/hardware/pvr/pvr_prim.c | sed '/^#include/d;/^void pvr_poly_cxt_col_mod/,$d'; } > $T/prim.c
{ echo '#include <stdint.h>'; echo '#include <dc/pvr.h>'; cat $T/prim.c; } > $T/pvr_prim.inc
mkdir -p $T/s/kos $T/s/arch $T/s/dc                      # the kernel headers pvr.h asks for but the header words do not need
echo 'typedef struct kos_img kos_img_t;' > $T/s/kos/img.h; : > $T/s/dc/memory.h; : > $T/s/dc/sq.h; printf '#define PAGESIZE 4096\n#define HW_TYPE_RETAIL 0\n#define hardware_sys_mode(p) 0\n' > $T/s/arch/arch.h
cp $KOS_BASE/include/kos/cdefs.h $KOS_BASE/include/kos/regfield.h $T/s/kos/
gcc -O1 -w -I$T -I$T/s -I$D/include -o $T/t tests/pvr/hdr_words.c && $T/t
