#!/bin/sh
# Host equality run of the name search 0x00527A60 (src/game/asm_c/name_find_00527A60.cpp) against the translated original: tables of both kinds, asked again and
# again while they are replaced, cut short, moved and emptied in place, and names whose bytes change.  usage (from ports/dreamcast): sh tests/asm_c/test_nodefind.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-300000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_nodefind: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_nodefind.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -Isrc/game/asm_c -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
$PY tools/bin2asm.py 00527A60 > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m.cpp; sed -i -e 's/func_00527A60/orig_00527A60/g' -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m.cpp; $CXX -c -o $T/m.o $T/m.cpp
cat > $T/h.cpp <<'C'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <algorithm>
#include <vector>
#include <string>
typedef uint32_t u32; typedef uint64_t u64; typedef int32_t s32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define H 0x30000000u
#define SZ 0x20000u
static long cmps;
extern "C" { u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); } void *mips_resolve(u32 a) { return PT(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return PT(a); }
void *dc_ic_miss(void *, u32 a) { return PT(a); }
s32 func_00681890(u32 a, u32 b) { cmps++; return strcmp((char *)PT(a), (char *)PT(b)); }
s32 orig_00527A60(u32, u32), func_00527A60(u32, u32); }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
enum { T = 6, NAMES = H + 0x8000, KEYS = H + 0x18000 };
static u32 tab(int k) { return H + 0x40 * k; }
static void name(u32 a, u32 v) { sprintf((char *)PT(a), "%s_%u", v % 3 ? "Bone" : "B", v); }
static void build(int k) {   /* table k anew at the same address; its entries lie in one of two places */
    const u32 t = tab(k), n = rnd() % 41, e = H + 0x1000 + 0x800 * k + (rnd() % 2) * 0x400, s = NAMES + 0x2000 * k; std::vector<std::string> v; u32 x = rnd() % 20;
    for (u32 i = 0; i < n; i++) { name(s, x); v.push_back((char *)PT(s)); x += 1 + rnd() % 3; }
    const u32 kind = rnd() % 8 ? rnd() % 2 : 2; if (kind == 1) std::sort(v.begin(), v.end()); else for (u32 i = n; i > 1; i--) std::swap(v[i - 1], v[rnd() % i]);
    W(t) = kind; W(t + 4) = n; W(t + 8) = e; for (u32 i = 0; i < n; i++) { strcpy((char *)PT(s + 32 * i), v[i].c_str()); W(e + 8 * i) = rnd() % 5 ? i : rnd(); W(e + 8 * i + 4) = s + 32 * i; }
}
int main(int, char **v) {
    if (mmap(PT(H), SZ, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (int k = 0; k < T; k++) build(k); for (u32 k = 0; k < 64; k++) name(KEYS + 32 * k, rnd() % 90);
    long found = 0, none = 0, skipped = 0, c0 = 0, c1 = 0;
    for (long i = 0; i < atol(v[1]); i++) {
        const u32 what = rnd() % 200; const int k = rnd() % T; const u32 t = tab(k), n = W(t + 4), e = W(t + 8);
        if (what == 0) build(k);
        else if (what == 1 && n) W(t + 4) = n - 1;                                         /* one node less */
        else if (what == 2 && n > 1 && !W(t)) { const u32 a = rnd() % n, b = rnd() % n, x = W(e + 8 * a), y = W(e + 8 * a + 4); W(e + 8 * a) = W(e + 8 * b); W(e + 8 * a + 4) = W(e + 8 * b + 4); W(e + 8 * b) = x; W(e + 8 * b + 4) = y; }
        else if (what == 3 && n) W(e + 8 * (rnd() % n)) = rnd();                           /* another number for the same name */
        else if (what == 4) name(KEYS + 32 * (rnd() % 64), rnd() % 90);                    /* other text at the same address */
        const u32 key = KEYS + 32 * (rnd() % 64);
        if (W(t) == 1) { bool in = false; for (u32 j = 0; j < W(t + 4); j++) in |= !strcmp((char *)PT(key), (char *)PT(W(W(t + 8) + 8 * j + 4))); if (!in) { skipped++; continue; } }   /* the original never comes back from most of these */
        cmps = 0; const s32 a = orig_00527A60(t, key); c0 += cmps; cmps = 0; const s32 b = func_00527A60(t, key); c1 += cmps;
        if (a != b) { printf("test_nodefind: FAIL case %ld: %d, now %d\n", i, a, b); return 1; }
        (a == -1 ? none : found)++;
    }
    if (!found || !none) { printf("test_nodefind: FAIL not everything tried\n"); return 1; }
    printf("test_nodefind: %ld found, %ld not, 0 wrong; compares %ld, now %ld\n", found, none, c0, c1); return 0;
}
C
$CXX -c -o $T/h.o $T/h.cpp
cp src/game/asm_c/name_find_00527A60.cpp $T/n.cpp
run() { $CXX -o $T/x $T/h.o $T/m.o $T/n.cpp && timeout 100 $T/x $N; }
run
neg() { cp $T/n.cpp $T/keep; sed -i "$2" $T/n.cpp; cmp -s $T/keep $T/n.cpp && { echo "test_nodefind: negative control ($1) did not apply"; exit 1; }
  if run > $T/out 2>&1; then echo "test_nodefind: negative control ($1) passed"; exit 1; fi; grep -q "FAIL case" $T/out || { cat $T/out; exit 1; }; cp $T/keep $T/n.cpp; echo "test_nodefind: negative control ($1) FAILs as required"; }
neg "name not compared" 's/(s32)l < n \&\& !func_00681890(name, W(e + 8 \* l + 4))/(s32)l < n \&\& l/'
neg "count not looked at" 's/(s32)l < n \&\& !func/!W(e + 8 * l + 4) == 0 \&\& !func/'
neg "other kinds" 's|if (kind > 1) return -1;||; s|if (!kind) {|if (kind != 1) {|'
neg "number kept from the search" 's/^    static uint16_t last\[128\];/&  static s32 num[128];/; s/return (s32)W(e + 8 \* l);/return num[h];/; s/last\[h\] = (uint16_t)i;/& num[h] = (s32)W(e + 8 * i);/'
echo "test_nodefind: PASS"
