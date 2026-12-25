/* harness of test_hkbox.sh: bounds of a box 0x594AF0, box against box 0x603330, set-up of box against box 0x5F4700 and the walk over an island's pairs 0x6372C0,
 * translated originals against src/game/asm_c/hk_box*.cpp and hk_island_006372C0.cpp; what they call is recorded */
#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
#define M8(a) (*(uint8_t *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
enum { H = 0x30000000, LEN = 0x8000, IN_ = H, A = H + 0x100, B = H + 0x200, ENV = H + 0x300, SA = H + 0x400, SB = H + 0x500, DATA = H + 0x600, ENTRY = H + 0x700, TRACK = H + 0x800, DISP = H + 0x1000, SEC = H + 0x5000, WATCH = H + 0x7000, VT = H + 0x7100, MGR = H + 0x7200 };
static u32 lg[8192], nl, calls; static u64 seed;
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 hsh(void) { u64 x = seed ^ ++calls * 0x9FB21C651E98DF25ull; x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; return (u32)x; }
static f32 rf(f32 m) { return ((f32)rnd() / 2147483648.0f - 1.0f) * m; }
static void L(u32 v) { if (nl >= 8192) { printf("log full\n"); exit(3); } lg[nl++] = v; }
extern "C" {
u32 dc_mips_argsp; u64 dc_rmemo[2048]; void mips_trap_insn(const char *, u32) { printf("the profiling stream\n"); exit(3); }
unsigned char *h_frame(unsigned n) { static unsigned char f[0x8000] __attribute__((aligned(16))); if (n > sizeof f) exit(3); return f; }
u32 orig_00594AF0(u32, u32, u32, u32, u32, u32, u32, u32, FF); void func_00594AF0(u32, u32, u32, f32);
u32 orig_005F4700(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005F4700(u32, u32, u32, u32, u32);
u32 orig_00603330(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_00603330(u32, u32);
u32 orig_006372C0(u32, u32, u32, u32, u32, u32, u32, u32, FF); void func_006372C0(u32, u32, u32);
u32 func_00605750(u32 s, u32 d) { L(1); L(d); for (u32 k = 0; k < 0xB8; k += 4) if (k != 0x1C) L(M32(s + k)); M8(d + 0x21) = hsh(); for (u32 k = 0xC0; k < 0x130; k += 4) M32(s + k) = 7; return 0; }
u32 func_005FFB40(u32 e, u32 in, u32 f) {
    L(2); L(e); L(in); L(M32(f) == f + 16); L(M32(f + 4)); L(M32(f + 0x3030)); L(M32(f + 0x3044)); L(M32(f + 0x3048)); L(M32(f + 0x3080)); L(M32(in + 0x60)); L(M32(in + 0x10));
    const u32 h = hsh(); if (h & 1) M32(f) += 0x30 * (1 + (h >> 8) % 4); if (h & 2) MF(f + 0x3030) = (f32)(h >> 24); M32(f + 0x3080) = h; if (h & 4) M32(e + 0x10) = h; return 0;
}
u32 func_00637810(u32 s, u32 f, u32 e) { L(3); L(s); L(e); L(M32(f + 0x3030)); M32(f + 0x3044) = hsh(); return 0; }
}
static u32 watch(u32 out, u32 w) { L(4); L(w); const u32 h = hsh(); M8(out) = h % 40 != 0; if (h % 41 == 0) M32(w + 4) = 1; return 0; }
static u32 points(u32 m, u32 a, u32 b, u32 in, u32 f) { L(5); L(m); L(a); L(b); L(in); L(M32(f) - f); return 0; }
extern "C" void *mips_resolve(u32 a) { if (a == 0x68) return (void *)watch; if (a == 0x20) return (void *)points; printf("call of %x\n", a); exit(3); }
extern "C" void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
int main(int, char **argv) {
    const long N = atol(argv[1]); long bad = 0, stops = 0, ends[6] = {0}; u64 total = 0;
    if (mmap(PT(H), 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x820000), 0x60000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    M32(0x826EC0) = 0x4479FFFF; M32(0x826EC8) = 0xDBB1A2BC;   /* the game's limits */
    fesetround(FE_TOWARDZERO); static unsigned char before[LEN], after[2][LEN]; static u32 l0[8192];
    for (long it = 0; it < N && bad < 4; it++) {
        const int which = it % 4; seed = rs;
        for (u32 k = 0; k < 0x1000; k += 4) MF(H + k) = rf(k & 64 ? 3 : 0.5f);
        M32(0x872F68) = H + 0x7300; M32(H + 0x7304) = M32(H + 0x730C) = 0; M32(0x872F64) = WATCH; M32(WATCH) = VT; M32(WATCH + 4) = rnd() % 50 == 0; M32(VT + 0x68) = 0x68; M32(VT + 0x20) = 0x20; M32(MGR) = VT;
        M32(IN_) = A; M32(IN_ + 4) = B; M32(IN_ + 8) = ENV; M32(A) = SA; M32(B) = SB;
        if (which == 2) {
            for (u32 k = 0; k < 0x4000; k += 4) M32(DISP + k) = rnd();
            const u32 n = rnd() % 4; M32(ENV) = DISP; M32(TRACK + 0x60) = H + 0x900; M32(TRACK + 0x64) = n;
            for (u32 i = 0; i < n; i++) {
                const u32 s = SEC + 0x400 * i, last = i == n - 1 ? 16 * (rnd() % 33) : 0x200; u32 p = 0; M32(H + 0x900 + 4 * i) = s; if (i == n - 1) M32(TRACK + 0x5C) = last;
                while (p < last) { for (u32 k = 0; k < 32; k += 4) M32(s + p + k) = rnd(); u32 z = 16 * (2 + rnd() % 7); M8(s + p + 3) = z; M32(s + p + 8) = MGR; M8(s + p + 12) = rnd() % 64; p += z; }
            }
        }
        if (which == 3) {   /* a turned box, sometimes along the axes; sizes and centre so that every axis parts some pairs */
            const f32 z = rnd() % 4 == 0 ? 0.0f : 1.0f, q[4] = {rf(1), rf(1) * z, rf(1) * z, rf(1)}, n = 2 / (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3] + 1e-9f); const int f = rnd() % 40 == 0;
            const f32 R[9] = {1 - n * (q[1] * q[1] + q[2] * q[2]), n * (q[0] * q[1] - q[2] * q[3]), n * (q[0] * q[2] + q[1] * q[3]), n * (q[0] * q[1] + q[2] * q[3]), 1 - n * (q[0] * q[0] + q[2] * q[2]), n * (q[1] * q[2] - q[0] * q[3]), n * (q[0] * q[2] - q[1] * q[3]), n * (q[1] * q[2] + q[0] * q[3]), 1 - n * (q[0] * q[0] + q[1] * q[1])};
            for (u32 j = 0; j < 3; j++) for (u32 k = 0; k < 3; k++) MF(DATA + 0x20 + 16 * j + 4 * k) = f ? (f32)(j == k) : R[3 * j + k];
            for (u32 k = 0; k < 8; k++) MF(DATA + 0x60 + 4 * k) = 0.05f + rf(0.5f) * rf(1) + 0.5f; for (u32 k = 0; k < 4; k++) { MF(DATA + 0x80 + 4 * k) = 0.02f; MF(DATA + 0xC0 + 4 * k) = rf(1.6f); MF(A + 4 * k) = 0.02f; }
            for (u32 k = 0; k < 3; k++) MF(DATA + 0xD0 + 4 * k) = MF(DATA + 0x20 + 16 * k) * MF(DATA + 0xC0) + MF(DATA + 0x24 + 16 * k) * MF(DATA + 0xC4) + MF(DATA + 0x28 + 16 * k) * MF(DATA + 0xC8);
            for (u32 k = 0xE0; k < 0x130; k += 4) M32(DATA + k) = 0x7777;
        }
        memcpy(before, PT(H), LEN); u32 r[2] = {0, 0}, n0 = 0; const f32 margin = rf(1);
        for (int p = 0; p < 2; p++) {
            memcpy(PT(H), before, LEN); nl = calls = 0;
            if (which == 0) { if (p) func_00594AF0(SA, SB, DATA, margin); else orig_00594AF0(SA, SB, DATA, 0, 0, 0, 0, 0, margin, 0, 0, 0, 0, 0, 0, 0); }
            else if (which == 1) r[p] = p ? func_005F4700(IN_, ENTRY, DATA, 0, 0x1234567) : orig_005F4700(IN_, ENTRY, DATA, 0, 0x1234567, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            else if (which == 3) { r[p] = p ? func_00603330(DATA, A) : orig_00603330(DATA, A, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); if (p) { int e = 0; while (e < 5 && M32(DATA + 0xE0 + 16 * e) != 0x7777) e++; if (r[p] == (e == 5)) { printf("box pair: result %u after %d parts\n", r[p], e); bad++; } ends[e]++; } }
            else if (p) func_006372C0(0x55, TRACK, ENV); else orig_006372C0(0x55, TRACK, ENV, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            memcpy(after[p], PT(H), LEN); if (!p) { memcpy(l0, lg, 4 * nl); n0 = nl; }
        }
        total += nl; stops += which == 2 && M32(WATCH + 4) == 1;
        if (r[0] != r[1] || n0 != nl || memcmp(l0, lg, 4 * nl) || memcmp(after[0], after[1], LEN)) {
            bad++; u32 k = 0, j = 0; while (k < nl && k < n0 && l0[k] == lg[k]) k++; while (j < LEN && after[0][j] == after[1][j]) j++;
            printf("function %d: result %x %x, log %u %u, first at %u: %x %x, memory at +%x\n", which, r[0], r[1], n0, nl, k, l0[k], lg[k], j);
        }
    }
    printf("test_hkbox: %ld calls, a quarter each of 594AF0, 5F4700, 6372C0, 603330: %ld differ (%llu words logged, %ld stopped by the watchdog; box pairs apart on a's axes %ld, b's %ld, edges %ld %ld %ld, not apart %ld)\n", N, bad, (unsigned long long)total, stops, ends[0], ends[1], ends[2], ends[3], ends[4], ends[5]); return bad != 0;
}
