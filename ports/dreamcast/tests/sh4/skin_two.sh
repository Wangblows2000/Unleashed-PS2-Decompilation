#!/bin/bash
# tests/sh4/skin_two.sh: the two-layer kernels of dc_skin_sh4.c on the interpreter against the separate ones and C; then five wrong copies, which must FAIL
set -e
cd "$(dirname "$0")/../.."; O=$(mktemp -d); trap 'rm -r "${O:?}"' EXIT; export PATH=$PATH:/opt/toolchains/sh-elf/bin; K=src/platform/dc_skin_sh4.c
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
run() { sh-elf-gcc -ml -m4-single -O2 -w -fno-builtin ${CASES:+-DCASES=${CASES}u} -Isrc/platform -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start -o $O/t.elf tests/sh4/skin_two.c tests/sh4/bare.c $O/mc.c $1 -lgcc && timeout 100 $O/sh4run -a $O/t.elf; }
echo 'void *memcpy(void *d, const void *s, unsigned n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }' > $O/mc.c
run $K
sed '/SEC(dc_skin_e13)/,$ s/mov.l	r9,@r7/mov.l	r8,@r7/' $K > $O/a.c; run $O/a.c
sed '/SEC(dc_skin_uv)/,$ s/xtrct	r6,r7/xtrct	r1,r7/' $K > $O/b.c; run $O/b.c
sed '/SEC(dc_skin_rng)/,$ s/cmp\/gt	r2,r13/cmp\/gt	r2,r10/' $K > $O/c.c; run $O/c.c
sed '/SEC(dc_skin_e13p)/,/END(dc_skin_e13p)/ s/xtrct	r1,r2/xtrct	r11,r2/' $K > $O/d.c; run $O/d.c
sed '/SEC(dc_skin_e12p)/,/END(dc_skin_e12p)/ s/xtrct	r11,r12/xtrct	r14,r12/' $K > $O/f.c; run $O/f.c
