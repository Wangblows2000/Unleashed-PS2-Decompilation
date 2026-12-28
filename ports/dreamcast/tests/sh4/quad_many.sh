#!/bin/sh
# tests/sh4/quad_many.sh: dc_quads_draw on the interpreter against a quad at a time (quad_many.c); then wrong copies of it, each must show.  COUNT=FILE: the instructions of FILE's dc_quads_draw and of the source's
set -e
cd "$(dirname "$0")/../.."; O=$(mktemp -d); trap 'rm -r "${O:?}"' EXIT; export PATH=/opt/toolchains/sh-elf/bin:$PATH:/opt/toolchains/dc/sh-elf/bin; K=src/platform/dc_quad.c
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
printf '#include <stddef.h>\nvoid *memcpy(void *d, const void *s, size_t n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }\nvoid *memset(void *d, int c, size_t n) { char *a = d; while (n--) *a++ = c; return d; }\nint memcmp(const void *d, const void *s, size_t n) { const unsigned char *a = d, *b = s; for (; n--; a++, b++) if (*a != *b) return *a - *b; return 0; }\n' > $O/mc.c
{ echo '#include <stdint.h>'; echo 'enum { TA_OP = 0, TA_PT = 1, TA_TR = 2, TA_NLISTS = 3 };'; echo 'extern uint32_t ta_less[3], ta_farn[3], ta_cnt[3], *ta_wp[3]; extern uint16_t ta_farr[3][128][2];'; sed -n '/^#define TA_FAR_/p;/^static inline void ta_far_add/,/^}/p;/^static inline void ta_far(/,/^}/p' src/pvr/pvr_ta.h; } > $O/pvr_ta.h
run() { sh-elf-gcc -I$O -ml -m4-single -Os -w -fno-builtin -mno-ieee -ffp-contract=fast -DDC_VU1_NO_TRACE -Isrc/platform -Isrc -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start -o $O/t.elf tests/sh4/quad_many.c tests/sh4/bare.c $O/mc.c $1 -lgcc && timeout 200 $O/sh4run -a -m $O/t.elf; }
if [ -n "$COUNT" ]; then for f in $COUNT $K; do echo "$f"; run $f | tail -1; done; exit 0; fi
run $K | tee $O/l; grep -q PASS $O/l
for f in 's/w = 1.0f;$/w = 1.01f;/;s/__asm__("fr3") = 1.0f/__asm__("fr3") = 1.01f/' 's/us\[h\] + d0/us[h]/' 's/h == 3 ? EOL : VTX/VTX/' 's/if (!near \&\& /if (0 \&\& /' 's/(X\[0\] < r\[0\]) | //' 's/yy - 2048.0f) < 2040.0f/yy - 2048.0f) < 20400.0f/' \
    's/vs\[h\] = (uv\[4 + h\]/vs[h] = (uv[h]/' 's/w8\[7\] = fm ?/w8[7] = !fm ?/' 's/qm_load((const float \*)e);/qm_load((const float *)(w + DC_QUADS_HEAD));/'; do
    sed "$f" $K > $O/f.c; if cmp -s $O/f.c $K; then echo "quad_many: fault does not apply: $f"; exit 1; fi; run $O/f.c > $O/l 2>&1 || true; if grep -q PASS $O/l; then echo "quad_many: fault not seen: $f"; exit 1; fi
done; echo "quad_many: 9 faults seen"
