#!/bin/sh
# Host check of the game behaviour policy src/platform/dc_gamecut.c (HUD half rate, Havok pool GC throttle) against
# stub originals (tests/asm_c/test_gamecut.c). Negative controls (one per rule) must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_gamecut.sh
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/test_gamecut.XXXXXX); trap 'rm -rf $T' EXIT   # on disk: /tmp is a shared RAM tmpfs
CC="gcc -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
$CC -o $T/t tests/asm_c/test_gamecut.c src/platform/dc_gamecut.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_gamecut.c > $T/mut.c
  if cmp -s src/platform/dc_gamecut.c $T/mut.c; then echo "test_gamecut: negative control ($1) did not apply"; exit 1; fi
  if $CC -o $T/m tests/asm_c/test_gamecut.c $T/mut.c && ! $T/m > $T/mut.out; then echo "test_gamecut: negative control ($1) FAILs as required"
  else echo "test_gamecut: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "HUD always skips" 's/if (!hud_skipped \&\& !hud_dirty) {/if (1) {/'
neg "HUD carry dropped" 's/const float dt = hud_skipped ? hud_acc + f12 : f12;/const float dt = f12;/'
neg "HUD outside node rebuild ignored" 's/if (!hud_in) hud_dirty = 1;/(void)hud_in;/'
neg "HUD outside node rebuild 28E300 ignored" '/__wrap_func_0028E300(GC_ARGS) {/{n;d}'
neg "HUD inside node rebuild forces" 's/if (!hud_in) hud_dirty = 1;/hud_dirty = 1;/'
neg "HUD busy guard" 's/steady = p50 \&\& !GC_W8(p50 + 0xA40) \&\& dto/steady = p50 \&\& dto/'
neg "HUD dt override guard" 's/ \&\& GC_F32(dto + 8) == 0.0f;/;/'
neg "HUD h4 guard" 's/ \&\& !(GC_W16(a0 + 4) \& 4u)) {/) {/'
neg "HUD pause guard" 's/if (GC_W16(GM_PAUSE) \& 4u) return 1;//'
neg "HUD pause bit" 's/GC_W16(GM_PAUSE) \& 4u/GC_W16(GM_PAUSE)/'
neg "HUD press guard" 's/return p \&\& GC_W32(p + 8);/return 0;/'
neg "HUD held buttons force" 's/return p \&\& GC_W32(p + 8);/return p \&\& GC_W32(p + 4);/'
neg "HUD run-in" 's/#define HUD_RUNIN 360.0f/#define HUD_RUNIN 36.0f/'
neg "HUD task identity" 's/if (mgr \&\& a0 == hud_obj \&\& /if (mgr \&\& /'
neg "GC never runs in play" 's/else if (++gc_n < GC_EVERY)/else if (1)/'
neg "GC growth threshold" 's/>= (int32_t)GC_GROW)/> (int32_t)GC_GROW)/'
neg "GC play state" 's/GC_W32(ms + 0x1C) == 8u/1/'
neg "GC first call" 's/if (pool \&\& pool == gc_pool \&\& /if (pool \&\& /'
