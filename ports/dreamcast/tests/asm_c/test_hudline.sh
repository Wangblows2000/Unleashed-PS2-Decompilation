#!/bin/sh
# Host test of the perf line's drawing (src/prof/dc_hud.c); see test_hudline.c.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/test_hudline.XXXXXX); trap 'rm -rf $T' EXIT
mkdir -p $T/arch $T/dc
echo 'static inline uint64_t timer_us_gettime64(void) { return now_us; } static inline uint64_t timer_ms_gettime64(void) { return now_us / 1000; }' > $T/arch/timer.h
echo 'int vblank_handler_add(void *, void *);' > $T/dc/vblank.h
sed -e 's|"\.\./platform/|"|' -e 's/\*(volatile uint32_t \*)(d + /writes++, &/' src/prof/dc_hud.c > $T/hud.c
build() { gcc -O1 -w -DDC_NOSTATS -DHUD_C="\"$1\"" -I $T -I src/platform -o $T/t tests/asm_c/test_hudline.c; }
build hud.c; $T/t
neg() {
  sed "$2" $T/hud.c > $T/mut.c
  if cmp -s $T/hud.c $T/mut.c; then echo "test_hudline: negative control ($1) did not apply"; exit 1; fi
  build mut.c
  if $T/t > /dev/null; then echo "test_hudline: negative control passed: the test cannot see ($1)"; exit 1; else echo "test_hudline: negative control ($1) FAILs as required"; fi
}
neg "older line not cleared" 's/        full = (m .*/        full = 0;/'
neg "every mark taken for the current one" 's/if (m == mark) return;/if ((m \& 0xFFFF) == MARK) return;/'
neg "a stall keeps the old text" 's/if (late \&\& sof == drawn_sof)/if (0)/'
