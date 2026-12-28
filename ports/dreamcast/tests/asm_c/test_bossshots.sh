#!/bin/sh
# Host run of the shots of Egg Raybird: func_00490450 (src/game/asm_c/boss_shots_00490450.cpp) against the translated original, both with the
# translated start 0x48FB20, flight 0x48F910 and stop 0x4905A0 of a shot, over random courses of a fight.  Asked after every step: the same memory but
# for the places of bodies whose collision is off, and a body is at the original's place when its collision goes on, and as long as it is on.
# usage (from ports/dreamcast): sh tests/asm_c/test_bossshots.sh [fights]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-300}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_bossshots: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_bossshots.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
for a in 00490450 0023B040 00201040 002013C0 0023AF90 00201100 00201DC0 0048FB20 0048FBA0 0048F910 004905A0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_00490450/orig_00490450/g" -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <initializer_list>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define H 0x30000000u
#define SZ 0x40000u
enum { C = H + 0x100, A = H + 0x200, S = H + 0x1000, G = H + 0x20000, D = H + 0x30000, VT = H + 0x3F000 };   /* controller, table, shots 0x400, holders and nodes 0x200, bodies 0x100: place + 0x40 */
static u32 moves, bad, second, starts, ons, seen_on; static f32 at_on[64][16];   /* the original's place when a collision went on */
extern "C" { u32 dc_mips_argsp; float dc_vu0_vf[32][4] = {{0, 0, 0, 1}}, dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); } void *mips_resolve(u32 a) { return PT(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return PT(a); }
void *dc_ic_miss(void *, u32 a) { return PT(a); }
u32 func_001FA490(u32 d, u32 s) { memmove(PT(d), PT(s), 64); return d; }
u32 func_001FA500(u32 d, u32 a, u32 b) { f32 r[16]; for (int c = 0; c < 4; c++) for (int l = 0; l < 4; l++) { f32 x = 0; for (int k = 0; k < 4; k++) x += F(a + 16 * k + 4 * l) * F(b + 16 * c + 4 * k); r[4 * c + l] = x; } memcpy(PT(d), r, 64); return d; }
u32 func_001F9D00(u32 d, u32 m) { for (int i = 0; i < 3; i++) F(d + 4 * i) = F(m + 48 + 4 * i); return d; } u32 func_001F9D70(u32 m, u32 v) { for (int i = 0; i < 3; i++) F(m + 48 + 4 * i) = F(v + 4 * i); return m; }
u32 func_000ED300(u32 d, u32 a, u32 b) { for (int i = 0; i < 3; i++) F(d + 4 * i) = F(a + 4 * i) + F(b + 4 * i); return d; } u32 func_000DB420(u32 d, u32 s) { return func_001F9D70(d - 48, s); }
f32 func_001EC4E0(u32, u32, u32, u32, u32, u32, volatile u32, volatile u32, f32 f) { return f / 60; } u32 func_000D6BD0(u32) { abort(); } u32 func_00200B20(u32, u32) { abort(); }
u32 func_00200A70(u32 b, u32 m) { moves++; memcpy(PT(b + 0x40), PT(m), 64); W(b + 0x80) = W(b + 0x28); return 0; }   /* (0x1FBDD0: a body moved by forces is woken, too) */
static u32 layer(u32 b, u32 l) { W(b + 0x14 + 0x70) = l; const u32 i = (b - D) / 0x100; if (l != W(0x872F88)) { ons++; if (!second) memcpy(at_on[i], PT(b + 0x40), 64); else if (memcmp(at_on[i], PT(b + 0x40), 64)) bad++; } return 0; }
u32 orig_00490450(u32, u32), func_00490450(u32, u32), func_0048FB20(u32, u32, u32, u32, f32), func_0048F910(u32, f32), func_004905A0(u32); }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(void) { return ((int)(rnd() % 20001) - 10000) * 1e-2f; }
static uint8_t w[2][SZ];
int main(int, char **v) {
    if (mmap(PT(H), SZ, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x7C2000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED || mmap(PT(0x872000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    for (int i = 0; i < 4; i++) F(0x7C2DE0 + 20 * i) = 1; W(0x872F88) = 31;
    u32 mo = 0, mn = 0, live = 0, steps = 0;
    for (long g = 0; g < atol(v[1]); g++) {
        const u32 n = rnd() % 65; memset(PT(H), 0, SZ); W(C + 0x10) = A; W(C + 0x14) = n;
        for (u32 i = 0; i < 64; i++) W(VT + 4 * i) = (u32)(uintptr_t)layer;
        for (u32 i = 0; i < n; i++) {
            const u32 o = S + 0x400 * i, h = G + 0x200 * i, b = D + 0x100 * i; W(A + 4 * i) = o;
            if (rnd() % 40) W(o + 0x4C) = h;
            const u32 id = 5 + rnd() % 9; W(o + 0x260) = rnd() % 40 ? id : id + 20;   /* (now and then a number that has no body) */
            W(h + 8) = h + 0x40; W(h + 0x4C) = id; W(h + 0x50) = b;
            W(h + 0x40) = h + 0x80; W(h + 0x8C) = id - 1; W(h + 0x90) = VT; W(h + 0x44) = h + 0xC0; W(h + 0xCC) = id + 1; W(h + 0xD0) = VT;
            W(b) = VT; W(b + 0x14) = 7; B(b + 0x18) = 0; W(b + 0x28) = rnd() % 20 == 0; if (g % 5 == 4 && rnd() % 8 == 0) B(b + 0x18) = 1;   /* (a collision that is on though the shot does not fly) */
            for (int k = 0; k < 16; k++) F(b + 0x40 + 4 * k) = rf(), F(o + 0x1E0 + 4 * k) = rf(), F(o + 0x220 + 4 * k) = rf();
            W(o + 0x1A8) = rnd() % 9 == 0;
        }
        memcpy(w[0], PT(H), SZ); memcpy(w[1], PT(H), SZ);
        for (int st = 0; st < 60; st++) {
            f32 m[16], own[16], sp[4]; for (f32 &x : m) x = rf(); for (f32 &x : own) x = rf(); for (f32 &x : sp) x = rf() / 50;
            static f32 lm[16] __attribute__((aligned(16))), lo[16] __attribute__((aligned(16))), ls[4] __attribute__((aligned(16)));
            memcpy(lm, m, 64); memcpy(lo, own, 64); memcpy(ls, sp, 16);
            const u32 op = rnd() % 8, who = n ? rnd() % n : 0, who2 = n ? rnd() % n : 0; const f32 life = (rnd() % 100) * .01f, dt = (rnd() % 3 + 1) * 1.f; const u32 stop = rnd() % 25 == 0;
            for (second = 0; second < 2; second++) {
                memcpy(PT(H), w[second], SZ); moves = 0;
                (second ? func_00490450 : orig_00490450)(C, (u32)(uintptr_t)lm); (second ? mn : mo) += moves;
                for (u32 i : {who, who2}) if (n && op < 3 && W(S + 0x400 * i + 0x4C) && !(F(S + 0x400 * i + 0x280) > 0)) { func_0048FB20(S + 0x400 * i, (u32)(uintptr_t)lo, (u32)(uintptr_t)ls, 0, life); starts++; }
                for (u32 i = 0; i < n; i++) if (W(S + 0x400 * i + 0x4C)) func_0048F910(S + 0x400 * i, dt);
                if (stop) { for (u32 i = 0; i < n; i++) if (!W(S + 0x400 * i + 0x4C)) F(S + 0x400 * i + 0x280) = 0; func_004905A0(C); }
                memcpy(w[second], PT(H), SZ);
            }
            steps++;
            for (u32 i = 0; i < n; i++) { uint8_t *b0 = w[0] + (D - H) + 0x100 * i, *b1 = w[1] + (D - H) + 0x100 * i; if (b1[0x18]) live++; else if (!*(u32 *)(b1 + 0x28)) memcpy(b1 + 0x40, b0 + 0x40, 64); }
            /* (compared from here on; the native's world keeps its own places) */
            static uint8_t c1[SZ]; memcpy(c1, w[1], SZ);
            if (memcmp(w[0], c1, SZ) || bad) { printf("test_bossshots: FAIL fight %ld step %d (%u at the wrong place when its collision goes on)\n", g, st, bad); return 1; }
            if (st % 2) for (u32 i = 0; i < n; i++) { uint8_t *b1 = w[1] + (D - H) + 0x100 * i; if (!b1[0x18] && !*(u32 *)(b1 + 0x28)) for (int k = 0; k < 16; k++) ((f32 *)(b1 + 0x40))[k] = -7777; }   /* a place nobody may use */
        }
    }
    if (!starts || !live || mn >= mo) { printf("test_bossshots: FAIL nothing tried (%u starts, %u live, moves %u -> %u)\n", starts, live, mo, mn); return 1; }
    printf("test_bossshots: %u steps, %u starts, %u collisions switched on, moves %u -> %u, 0 wrong\n", steps, starts / 2, ons / 2, mo, mn); return 0;
}
C
$CXX -c -o $T/h.o $T/h.cpp
sed -e 's/^        volatile u32 key = W(o + 0x260), it;/        static volatile u32 key, it; key = W(o + 0x260);/' -e 's/^        mat m, u; f32 v\[4\];/        static mat m, u; static f32 v[4];/' src/game/asm_c/boss_shots_00490450.cpp > $T/n.cpp   # addresses of 32 bits
run() { $CXX -o $T/x $T/h.o $T/m_*.o $T/n.cpp -lm && timeout 100 $T/x $N; }
run
neg() { cp $T/n.cpp $T/keep; sed -i "$2" $T/n.cpp; cmp -s $T/keep $T/n.cpp && { echo "test_bossshots: negative control ($1) did not apply"; exit 1; }
  if run > $T/out 2>&1; then echo "test_bossshots: negative control ($1) passed"; exit 1; fi; grep -q "FAIL fight" $T/out || { cat $T/out; exit 1; }; cp $T/keep $T/n.cpp; echo "test_bossshots: negative control ($1) FAILs as required"; }
neg "flying ones left out, too" 's/if (!B(b + 0x18) \&\& !W(b + 0x28)) continue;/if (!W(b + 0x28)) continue;/'
neg "bodies moved by forces left out" 's/ \&\& !W(b + 0x28)) continue;/) continue;/'
neg "place not kept" 's/^        func_001FA490(o + 0x1E0, at);/        if (B(o + 0x283)) func_001FA490(o + 0x1E0, at);/'
echo "test_bossshots: PASS"
