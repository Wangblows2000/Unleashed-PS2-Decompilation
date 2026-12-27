/* harness of test_csdtrack.sh. Range draw: random trees of 0-12 scenes with equal priorities, nested or not, scenes that change another's handle.
 * Channels: random tracks (1-7 keys, equal and falling times among them, every kind of key, every channel, with and
 * without references and loop), times before, at, between and after the keys. Compared: the value, the flag, the calls that leave the unit. */
#include <fenv.h>
#include <math.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define H 0x30000000u
#define U8 u32, u32, u32, u32, u32, u32, u32, u32
#define F8 f32, f32, f32, f32, f32, f32, f32, f32
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static u32 lg[2][256], nl[2]; static int pass_; static jmp_buf stop;
static void lo(u32 v) { if (nl[pass_] < 256) lg[pass_][nl[pass_]] = v; nl[pass_]++; }
extern "C" {
volatile u32 dc_mips_argsp;
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(H + 0x80000 + at); at += n; return p; }
void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); }
static u64 cs; static u32 cr(void) { cs ^= cs << 13; cs ^= cs >> 7; cs ^= cs << 17; return (u32)(cs >> 16); }
static u32 scenes;
static u32 virt(u32 self, u32 a) { lo(4); lo(self); lo(a); lo(M32(0x881350)); if (cr() % 4 == 0 && scenes) M32(H + 0x1014 + 0x40 * (cr() % scenes)) = H + 0x2000 + 8 * (cr() % 16); return cr(); }
static u32 virt_step(u32 self, f32 dt) { lo(7); lo(self); lo(fw(dt)); if (cr() % 4 == 0 && scenes) M32(H + 0x1014 + 0x40 * (cr() % scenes)) = H + 0x2000 + 8 * (cr() % 16); return cr(); }
void *dc_ic_miss(void *, u32 a) { lo(a); return a == 0x123454 ? (void *)virt_step : (void *)virt; } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { lo(a); return a == 0x123454 ? (void *)virt_step : (void *)virt; }
/* a tail call (0xFEA60's) resolves here, the native one through its cache's miss: the same record */
void *mips_resolve(u32 a) { return dc_ic_miss(0, a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return dc_ic_miss(0, a); }
void func_00285370(void) { lo(8); } void func_00284CF0(u32 s) { lo(9); lo(s); }
u32 func_0028C810(void) { return 0x881350; }
u32 func_0028CC90(u32 o) { lo(5); lo(o); lo(M32(o)); if (cr() % 8 == 0) M32(o) += 2; return 0; } u32 func_0028CCD0(u32 o) { lo(6); lo(o); lo(M32(o)); return 0; }
/* 0x28B990: gives the value back untouched for other channels and old scenes (its first branches); recorded only where it does something */
u32 func_0028B990(u32 out, u32 ch, u32 scene, u32 ref, f32 v, f32 w) {
    if ((ch != 1 && ch != 2) || (s32)M32(M32(scene + 4)) < 2) { M32(out) = fw(v); return 0; }
    lo(1); lo(ch); lo(scene); lo(ref); lo(fw(v)); lo(fw(w)); M32(out) = fw(v * 0.75f + w); return 0;
}
f32 func_0067B4D0(f32 a, f32 b) { lo(2); lo(fw(a)); lo(fw(b)); return fmodf(a, b); }
u32 func_0027F610(U8, F8) { lo(3); longjmp(stop, 1); }
u32 orig_002841E0(U8, F8), func_002841E0(u32, f32, f32), orig_00284150(U8, F8); void func_00284150(u32, f32);
u32 orig_0028B220(U8, F8); u32 func_0028B220(u32, u32, u32, u32, u32, u32, f32, f32);
}
/* a random binary tree over the scenes a .. b - 1, priorities rising */
static u32 grow(u32 a, u32 b, u32 up) {
    if (a >= b) return 0;
    const u32 m = a + rnd() % (b - a), n = H + 0x1000 + 0x40 * m;
    M32(n + 8) = up | (rnd() & 1); M32(n) = grow(a, m, n); M32(n + 4) = grow(m + 1, b, n); return n;
}
static long ranges(long N) {
    const u32 S = H + 0x800, OBJ = H + 0x2200; long bad = 0, drawn = 0; static u8 mem[2][0x2000]; u32 cnt[2];
    for (long i = 0; i < N; i++) {
        scenes = rnd() % 13; f32 k = -2.0f;
        for (u32 j = 0; j < 16; j++) { M32(H + 0x2000 + 8 * j) = OBJ + 0x10 * j; M32(OBJ + 0x10 * j) = H + 0x2400; }
        M32(H + 0x2424) = 0x123450; M32(H + 0x2420) = 0x123454;
        for (u32 j = 0; j < scenes; j++) { const u32 n = H + 0x1000 + 0x40 * j; if (rnd() % 3) k += (f32)(rnd() % 5) * 0.5f; M32(n + 0xC) = fw(k); M32(n + 0x14) = H + 0x2000 + 8 * (rnd() % 16); }
        M32(S + 0xC) = rnd() % 16 != 0; M32(S + 0x34) = rnd() % 16 ? H + 0x2000 : 0; M32(H + 0x2000) = rnd() % 16 ? OBJ : 0;
        for (u32 j = 0; j < scenes; j++) if (M32(H + 0x1014 + 0x40 * j) == H + 0x2000) M32(H + 0x1014 + 0x40 * j) = H + 0x2008;
        M32(S + 0x24) = 0; const u32 root = grow(0, scenes, S + 0x24); M32(S + 0x24) = root; { u32 f = S + 0x24; while (M32(f)) f = M32(f); M32(S + 0x2C) = f; }   /* the first scene */
        f32 a = (f32)(s32)(rnd() % 20) * 0.5f - 3.0f, b = a + (f32)(rnd() % 12) * 0.5f; const u32 depth = rnd() % 3; const u64 c0 = (u64)rnd() << 32 | rnd() | 1; const u32 sc0 = scenes;
        static u8 m0[0x2000]; if (M32(H + 0x2000) == 0) scenes = 0;   /* a scene without an object is no case of the game: no handle changes then */
        memcpy(m0, PT(H + 0x800), 0x2000);
        for (pass_ = 0; pass_ < 2; pass_++) {
            memcpy(PT(H + 0x800), m0, 0x2000); nl[pass_] = 0; cs = c0; M32(0x881350) = depth;
            if (pass_) func_002841E0(S, a, b); else orig_002841E0(S, 0, 0, 0, 0, 0, 0, 0, a, b, 0, 0, 0, 0, 0, 0);
            if (pass_) func_00284150(S, a); else orig_00284150(S, 0, 0, 0, 0, 0, 0, 0, a, 0, 0, 0, 0, 0, 0, 0);
            memcpy(mem[pass_], PT(H + 0x800), 0x2000); cnt[pass_] = M32(0x881350);
        }
        drawn += nl[0] > 6; scenes = sc0;
        if (nl[0] != nl[1] || nl[0] > 256 || memcmp(lg[0], lg[1], 4 * nl[0]) || cnt[0] != cnt[1] || memcmp(mem[0], mem[1], 0x2000)) bad++;
    }
    printf("test_csdtrack: %ld range draws and steps (%ld with scenes), %ld mismatches\n", N, drawn, bad);
    return bad;
}
int main() {
    if (mmap(PT(H), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x7CB000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    FILE *f = fopen(getenv("JUMP"), "rb"); if (!f || fread(PT(0x7CB810), 1, 60, f) != 60) return 2; fclose(f);
    const u32 OUT = H, FLAG = H + 8, TR = H + 0x10, TBL = H + 0x20, SC = H + 0x30, VER = H + 0x40, KEY = H + 0x100, REF = H + 0x200, RO = H + 0x300;
    if (mmap(PT(0x881000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    long bad = 0, by[4] = {0, 0, 0, 0}, stops = 0; const long N = getenv("CASES") ? atol(getenv("CASES")) : 3000000;
    for (long i = 0; i < N; i++) {
        const u32 n = 1 + rnd() % 7, ch = rnd() % 17, col = ch - 7 < 5; s32 time = rnd() % 3 ? 0 : (s32)(rnd() % 40) - 10;
        M32(TR) = rnd() % 4; M32(TR + 4) = n; M32(TR + 8) = KEY; M32(TBL) = REF; M32(SC + 4) = VER; M32(VER) = rnd() % 4;
        for (u32 k = 0; k < n; k++) {
            const u32 q = KEY + 24 * k;
            M32(q) = (u32)time; if (rnd() % 32 == 0) time -= rnd() % 5; else if (rnd() % 6) time += 1 + rnd() % 30;
            const f32 v = ch == 6 ? (f32)(rnd() % (rnd() % 64 ? 9000 : 12000)) : (f32)(s32)(rnd() % 20001 - 10000) / (1 + rnd() % 300);
            M32(q + 4) = col ? rnd() * 0x10001u : rnd() % 8 && k ? fw(v) : k ? M32(q - 20) : fw(v);
            M32(q + 8) = rnd() % 5; M32(q + 12) = fw((f32)(s32)(rnd() % 2001 - 1000) / 77.0f); M32(q + 16) = fw((f32)(s32)(rnd() % 2001 - 1000) / 77.0f); M32(q + 20) = rnd();
            M32(REF + 4 * k) = rnd() % 3 ? RO + 16 * k : 0; M32(RO + 16 * k + 4) = rnd(); M32(RO + 16 * k + 8) = fw((f32)(rnd() % 1000) / 3.0f);
        }
        const s32 b = (s32)M32(KEY + 24 * (rnd() % n)); const f32 t = rnd() % 3 == 0 ? (f32)b : (f32)b + (f32)(s32)(rnd() % 8001 - 4000) / 113.0f;
        const f32 dt = (f32)(s32)(rnd() % 3 - 1) * 0.5f; const u32 tbl = rnd() % 2 ? TBL : 0; u32 r[2][2];
        for (pass_ = 0; pass_ < 2; pass_++) {
            nl[pass_] = 0; M32(OUT) = 0xDEAD; M32(FLAG) = 1;
            if (setjmp(stop)) stops++;
            else if (pass_) func_0028B220(OUT, TR, tbl, ch, FLAG, SC, t, dt);
            else orig_0028B220(OUT, TR, tbl, ch, FLAG, SC, 0, 0, t, dt, 0, 0, 0, 0, 0, 0);
            r[pass_][0] = M32(OUT); r[pass_][1] = M32(FLAG);
        }
        by[nl[0] ? 1 : 0]++; by[2] += !r[0][1]; by[3] += t > (f32)(s32)M32(KEY) && t < (f32)(s32)M32(KEY + 24 * n - 24);
        const u32 m = nl[0] < 64 ? nl[0] : 64;
        if (nl[0] != nl[1] || memcmp(lg[0], lg[1], 4 * m) || memcmp(r[0], r[1], 8)) {
            if (bad++ < 5) printf("case %ld: channel %u, %u keys, t %g, dt %g: value %08x / %08x, flag %u / %u, calls %u / %u\n", i, ch, n, t, dt, r[0][0], r[1][0], r[0][1], r[1][1], nl[0], nl[1]);
        }
    }
    printf("test_csdtrack: %ld evaluations (%ld between the ends, %ld with calls out, %ld flags cleared, %ld stops), %ld mismatches\n", N, by[3], by[1], by[2], stops / 2, bad);
    return ranges(N / 5) || bad;
}
