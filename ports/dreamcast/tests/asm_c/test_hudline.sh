#!/bin/sh
# Host test of the perf line's texture (src/prof/dc_hud.c); see test_hudline.c.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hudline.XXXXXX); trap 'rm -rf $T' EXIT
mkdir -p $T/arch $T/dc
echo 'static inline uint64_t timer_us_gettime64(void) { return now_us; } static inline uint64_t timer_ms_gettime64(void) { return now_us / 1000; }' > $T/arch/timer.h
echo '#include <stddef.h>
void *pvr_mem_malloc(size_t);' > $T/dc/pvr.h
sed -e 's|"\.\./platform/|"|' src/prof/dc_hud.c > $T/hud.c
build() { gcc -O1 -w -DDC_NOSTATS $F -DHUD_C="\"$1\"" -I $T -I src/platform -o $T/t tests/asm_c/test_hudline.c; }
F=; build hud.c; $T/t                # the game: text for the report only, nothing drawn, no texture
F=-DDC_BENCH; build hud.c; $T/t      # BENCH=1: the line
neg() {
  sed "$2" $T/hud.c > $T/mut.c
  if cmp -s $T/hud.c $T/mut.c; then echo "test_hudline: negative control ($1) did not apply"; exit 1; fi
  build mut.c
  if $T/t > /dev/null; then echo "test_hudline: negative control passed: the test cannot see ($1)"; exit 1; else echo "test_hudline: negative control ($1) FAILs as required"; fi
}
neg "a shorter text keeps the old end" 's/for (uint32_t i = 0; i < NCH; i++) {/for (uint32_t i = 0; i < nc; i++) {/'
neg "no shadow" 's/ & ~l;/ \& 0;/'
