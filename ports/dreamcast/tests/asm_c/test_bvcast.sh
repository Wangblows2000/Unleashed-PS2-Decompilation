#!/bin/sh
# Host equality run of the cast against a body with a bounding shape 0x0057DE10 (src/game/asm_c/bv_cast_0057DE10.cpp) against the translated
# originals 0x57DE10 and 0x57C9A0. usage (from ports/dreamcast): sh tests/asm_c/test_bvcast.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_bvcast: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_bvcast.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -Isrc/game/asm_c -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"; S=src/game/asm_c/bv_cast_0057DE10.cpp
printf '%s\n' 'func_0057DE10 6 0 0 -' 'func_0057C9A0 6 0 0 -' > $T/masks.txt
for a in 0057DE10 0057C9A0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/func_\(0057DE10\|0057C9A0\)/orig_\1/g' -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <initializer_list>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define H 0x30000000u
static u32 rec[512], nr, hits, made; static void put(std::initializer_list<u32> l) { for (u32 x : l) if (nr < 512) rec[nr++] = x; }
static void words(u32 a, int n) { while (n--) { put({W(a)}); a += 4; } }
static void coll(u32 c) { if (!c) { put({0}); return; } words(c, 2); words(c + 16, 5); }
static void in_(u32 i) { words(i, 5); words(i + 0x20, 19); }
/* the bounding agent: hits or not; the maker; the inner agent */
static u32 bound(u32 g, u32 q, u32 a, u32 i, u32 c, u32 s) { put({1, g, a, c == s}); words(q, 4); in_(i); words(c, 2); put({W(c + 8) & 255, W(c + 0x2C)}); W(c + 8) = W(c + 8) & ~255u | (hits ? hits : 0); return 7; }
static u32 make_(u32 q, u32 a, u32 i, u32 o) { put({2, a, o}); words(q, 4); in_(i); return made; }
static u32 inner(u32 g, u32 q, u32 a, u32 i, u32 c, u32 s) { put({3, g, a}); words(q, 4); in_(i); coll(c); coll(s); return 9; }
extern "C" { u32 dc_mips_argsp; void mips_trap_insn(const char *, const char *) { abort(); } void mips_bad_jump(const char *, u32) { abort(); }
void *mips_resolve(u32 a) { return a == 0x101000 ? (void *)bound : a >= 0x102000 && a < 0x102000 + 160 ? (put({4, a}), (void *)make_) : a == 0x103000 ? (void *)inner : (abort(), nullptr); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
u32 orig_0057DE10(u32, u32, u32, u32, u32, u32), func_0057DE10(u32, u32, u32, u32, u32, u32); }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
int main(int, char **v) {
    if (mmap((void *)(uintptr_t)H, 0x4000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap((void *)0x872000, 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    const long N = atol(v[1]); long inn = 0; static uint8_t m0[0x4000], m1[0x4000]; static u32 r1[512];
    const u32 A = H, SA = H + 0x40, B = H + 0x80, SB = H + 0xC0, S1 = H + 0x100, S2 = H + 0x140, AG = H + 0x180, BV = H + 0x1C0, IN_ = H + 0x200, GI = H + 0x240, V1 = H + 0x280, V3 = H + 0x2C0, IP = H + 0x300, D = H + 0x1000, MON = H + 0x3F00;
    for (long i = 0; i < N; i++) {
        for (u32 a = H; a < H + 0x4000; a += 4) W(a) = rnd();
        W(0x872F68) = MON; W(MON + 4) = 9; W(MON + 12) = rnd() % 2 ? 9 : 5;
        W(A) = SA; W(SA + 12) = rnd() % 32; W(B) = SB; W(SB + 0x10) = S1; W(SB + 0x18) = S2; W(S2 + 12) = rnd() % 32;
        W(AG + 12) = BV; W(BV) = V1; W(V1 + 0x1C) = 0x101000; W(AG + 16) = rnd() % 3 ? GI : 0; made = GI; W(GI) = V3; W(V3 + 0x1C) = 0x103000;
        W(IP) = D; W(IP + 16) = rnd() % 2; for (int k = 0; k < 0x800; k++) ((volatile uint8_t *)(uintptr_t)(D + 0x1A0))[k] = rnd() % 40; for (int k = 0; k < 40; k++) W(D + 0x9A0 + 20 * k) = 0x102000 + 4 * k;
        hits = rnd() % 3 ? 1 + rnd() % 2 * 0x7F : 0; const u32 c = rnd() | 1, s = rnd() % 2 ? rnd() | 1 : 0; u32 n1 = 0;
        for (int k = 20; k < 24; k++) if (rnd() % 8 == 0) W(IP + 4 * k) = 0;
        memcpy(m0, (void *)(uintptr_t)H, 0x4000);
        for (int k = 0; k < 2; k++) {
            memcpy((void *)(uintptr_t)H, m0, 0x4000); nr = 0; k ? func_0057DE10(AG, A, B, IP, c, s) : orig_0057DE10(AG, A, B, IP, c, s);
            if (!k) { memcpy(m1, (void *)(uintptr_t)H, 0x4000); memcpy(r1, rec, sizeof rec); n1 = nr; }
        }
        inn += hits != 0;
        if (n1 != nr || memcmp(r1, rec, 4 * nr) || memcmp(m1, (void *)(uintptr_t)H, 0x4000)) { printf("test_bvcast: FAIL case %ld words %u %u\n", i, n1, nr); for (u32 j = 0; j < nr; j++) if (r1[j] != rec[j]) printf("  %u: %x %x\n", j, r1[j], rec[j]); return 1; }
    }
    printf("test_bvcast: %ld casts, %ld inside, 0 wrong\n", N, inn); return 0;
}
C
$CXX -c -o $T/h.o $T/h.cpp
sed 's/^    struct { alignas(16) u32 i\[28\]/    static struct { alignas(16) u32 i[28]/' $S > $T/s.cpp   # addresses of 32 bits for the host
run() { $CXX -o $T/x $T/h.o $T/m_*.o $1 && timeout 100 $T/x $N; }
run $T/s.cpp
neg() { sed "$2" $T/s.cpp > $T/n.cpp; cmp -s $T/n.cpp $T/s.cpp && { echo "test_bvcast: negative control ($1) did not apply"; exit 1; }
  if run $T/n.cpp > $T/out 2>&1; then echo "test_bvcast: negative control ($1) passed"; exit 1; fi; echo "test_bvcast: negative control ($1) FAILs as required"; }
neg "way back" 's/v ^ 0x80000000u/v/'
neg "table of the cast" 's/0x5A0 : 0x1A0/0x1A0 : 0x5A0/'
neg "start collector" 's/start ? P(&w.s) : 0/P(\&w.s)/'
neg "real shape" 's/W(sh + 0x18)/W(sh + 0x10)/'
echo "test_bvcast: PASS"
