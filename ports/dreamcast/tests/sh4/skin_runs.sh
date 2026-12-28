#!/bin/sh
# tests/sh4/skin_runs.sh: dc_skin_sh4.c's loops over a part's runs on the interpreter against the sums a vertex at a time; then seven wrong copies, each must show
set -e
cd "$(dirname "$0")/../.."; O=$(mktemp -d); trap 'rm -r "${O:?}"' EXIT; export PATH=$PATH:/opt/toolchains/sh-elf/bin; K=src/platform/dc_skin_sh4.c
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
printf '#include <stddef.h>\nvoid *memcpy(void *d, const void *s, size_t n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }\nvoid *memset(void *d, int c, size_t n) { char *a = d; while (n--) *a++ = c; return d; }\nint memcmp(const void *d, const void *s, size_t n) { const unsigned char *a = d, *b = s; for (; n--; a++, b++) if (*a != *b) return *a - *b; return 0; }\n' > $O/mc.c
run() { sh-elf-gcc -ml -m4-single -O2 -w -fno-builtin -mno-ieee -ffp-contract=off -Isrc/platform -Isrc -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start -o $O/t.elf tests/sh4/skin_runs.c tests/sh4/bare.c $O/mc.c $1 src/platform/dc_strip_sh4.c -lgcc && timeout 200 $O/sh4run -a $O/t.elf; }
run $K | tee $O/l; grep -q PASS $O/l
for f in 's/add	#-52,r5/add	#-32,r5/' 's/add	#-28,r4/add	#-28,r4/;s/cmp\/eq	r3,r2/cmp\/eq	r2,r2/' 's/add	#-40,r4/add	#-20,r4/' 's/add	#-42,r4/add	#-22,r4/' \
    '/SEC(dc_skin_lc)/,/END(dc_skin_lc)/s/fabs	fr11/fneg	fr11/' '/SEC(dc_skin_lf)/,/END(dc_skin_lf)/s/fadd	fr15,fr2/nop/' '/SEC(dc_skin_lc)/,/END(dc_skin_lc)/s/pref	@r2/add	#4,r5/'; do
    sed "$f" $K > $O/f.c; ! cmp -s $O/f.c $K; run $O/f.c > $O/l 2>&1 || true; if grep -q PASS $O/l; then echo "skin_runs: fault not seen: $f"; exit 1; fi
done; echo "skin_runs: 7 faults seen"
