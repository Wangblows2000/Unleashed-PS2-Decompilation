#!/bin/sh
# Host check of the allocator's front end (src/platform/dc_heaptake.h) against the translation of Heap_Alloc 0xD6550, 0xD5460, 0xD53D0, 0xD5570, 0xD5630; the
# general blocks 0xD59A0 / 0xD5BE0 are stand-ins. usage (from ports/dreamcast): sh tests/mem/heaptake_host.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "heaptake_host: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/heaptake.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
L="000D6550 000D5460 000D53D0 000D5570 000D5630"
CXX="g++ -include stdint.h -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
printf '%s\n' 'func_000D6550 4 0 0 -' 'func_000D5460 3 0 0 -' 'func_000D53D0 3 0 0 -' 'func_000D5570 1 0 0 -' 'func_000D5630 1 0 0 -' 'func_000D59A0 2 0 0 -' 'func_000D5BE0 2 0 0 -' > $T/masks.txt
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_\($(echo $L | sed 's/ /\\|/g')\)/orig_\1/g" -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <initializer_list>
typedef uint32_t u32; typedef uint8_t u8; typedef uint64_t u64;
static u32 lg[64], nl, seed; static void lo(u32 v) { if (nl < 64) lg[nl++] = v; }
extern "C" {
u32 dc_mips_argsp; void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); }
u32 func_000D59A0(u32 h, u32 n);
u32 func_000D5BE0(u32 h, u32 n);
u32 orig_000D6550(u32, u32, u32, u32);
}
#include HEAPTAKE
static u32 ans(void) { return seed % 3 ? 0x01000000u + (seed & 0xFFFF0u) : 0; }
u32 func_000D59A0(u32 h, u32 n) { lo(1); lo(h); lo(n); lo(HT_W(0x872C90)); lo(HT_W(0x872C98)); return ans(); }
u32 func_000D5BE0(u32 h, u32 n) { lo(2); lo(h); lo(n); lo(HT_W(0x872C90)); lo(HT_W(0x872C98)); return ans(); }
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
#define PT(a) ((void *)(uintptr_t)(a))
int main() {
    for (u32 p : {0x872000u, 0x877000u, 0x30000000u}) if (mmap(PT(p), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    static u8 a0[0x40], h0[0x400], b0[0x1000], a1[0x40], h1[0x400], b1[0x1000]; long bad = 0, small = 0; const long N = 400000;
    for (long i = 0; i < N && bad < 5; i++) {
        const u32 top = rnd() % 7; memset(PT(0x872C80), 0, 0x40);
        for (u32 k = 0; k <= top; k++) HT_B(0x872C90 + k) = rnd() % 12;
        if (rnd() % 2) HT_B(0x872C90 + top) = rnd() % 4 ? 11 : 5;
        HT_B(0x872C98) = top; HT_W(0x872C9C) = rnd() % 4; seed = rnd();
        for (u32 k = 0; k < 13; k++) { const u32 h = 0x877280 + 0x30 * k; HT_W(h + 0x20) = 0x30000000u + 0x40 * (rnd() % 60); HT_W(h + 0x24) = rnd() % 5 ? rnd() % 6 : -(rnd() % 3); HT_W(h + 0x28) = rnd() % 6; HT_W(h + 0x2C) = rnd() % 7; }
        for (u32 k = 0; k < 60; k++) HT_W(0x30000000u + 0x40 * k + 0x34) = 0x30000000u + 0x40 * (rnd() % 60);
        const u32 n = rnd() % 3 ? rnd() % 0x60 : rnd() % 2 ? 0x34 + rnd() % 3 : rnd() % 2 ? 0x3FE + rnd() % 6 : rnd() % 0x9000;
        memcpy(a0, PT(0x872C80), 0x40); memcpy(h0, PT(0x877280), 0x400); memcpy(b0, PT(0x30000000), 0x1000);
        nl = 0; const u32 r = orig_000D6550(n, 0, 0, 0), l = nl; static u32 g[64]; memcpy(g, lg, sizeof g);
        memcpy(a1, PT(0x872C80), 0x40); memcpy(h1, PT(0x877280), 0x400); memcpy(b1, PT(0x30000000), 0x1000);
        memcpy(PT(0x872C80), a0, 0x40); memcpy(PT(0x877280), h0, 0x400); memcpy(PT(0x30000000), b0, 0x1000);
        nl = 0; const u32 q = heap_take(n); small += r - 0x30000000u < 0x1000;
        if (r != q || l != nl || memcmp(g, lg, 4 * l) || memcmp(a1, PT(0x872C80), 0x40) || memcmp(h1, PT(0x877280), 0x400) || memcmp(b1, PT(0x30000000), 0x1000)) { bad++; printf("FAIL %ld: size %x, heap %u: %x %x, calls %u %u\n", i, n, a0[0x10 + top], r, q, l, nl); }
    }
    printf("heaptake_host: %ld calls, %ld small blocks, %ld wrong\n", N, small, bad);
    return bad != 0;
}
C
S=src/platform/dc_heaptake.h
run() { $CXX -DHEAPTAKE="\"$1\"" -o $T/x $T/h.cpp $T/m_*.o && timeout 60 $T/x; }
run $PWD/$S
neg() {
  sed "$2" $S > $T/n.h; if cmp -s $T/n.h $S; then echo "heaptake_host: negative control ($1) did not apply"; exit 1; fi
  if run $T/n.h > $T/out 2>&1; then echo "heaptake_host: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "heaptake_host: negative control ($1) FAILs as required"
}
neg "size of small blocks" 's/size < 0x35/size < 0x34/'
neg "most in use" 's/if ((int32_t)HT_W(h + 0x2C) < /if ((int32_t)HT_W(h + 0x2C) <= 0 \&\& (int32_t)HT_W(h + 0x2C) < /'
neg "second try" 's/if (r) return r;/return r;/'
neg "stack" 's/= 10;/= 11;/'
neg "whole pages" 's/id == 5/id == 4/'
echo "heaptake_host: PASS"
