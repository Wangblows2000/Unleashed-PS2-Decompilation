/* harness of test_ddmap.sh: `body` stands for 0x5DF450: a map with room for n, each body asked for and put in as the original does, another map made meanwhile */
#include <initializer_list>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define H 0x30000000u
#define U8 u32, u32, u32, u32, u32, u32, u32, u32
#define F8 f32, f32, f32, f32, f32, f32, f32, f32
#define Z(n) n, 0, 0, 0, 0, 0, 0, 0, 0
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 lg[2][512], nl, taken[2], held; static int side; static u32 keys[8], ask[40], pool[64], np;
static void lo(u32 v) { if (nl < 512) lg[side][nl++] = v; }
extern "C" {
volatile u32 dc_mips_argsp;
unsigned char *h_frame(unsigned n) { static unsigned at; static uint8_t m[0x40000] __attribute__((aligned(16))); at = (at + n + 31) & ~15u; if (at + n > sizeof m) at = 0; unsigned char *p = m + at; at += n; return p; }
void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); }
void *mips_resolve(u32) { abort(); } void *mips_resolve_w(u32, u32, u32, u32) { abort(); } void *dc_ic_miss(void *, u32) { abort(); } void *dc_ic_miss_w(void *, u32, u32, u32, u32) { abort(); }
u32 func_00552A30(u32, u32 n, u32) { taken[side]++; held++; const u32 a = pool[--np]; if (n > 0x400) abort(); memset(PT(a), 0x5A, 0x400); return a; }
u32 func_00552AF0(u32, u32 p, u32, u32) { if (p) { held--; pool[np++] = p; } return 0; }
u32 func_00552630(u32, u32, u32) { abort(); }
u32 orig_00549030(U8, F8), orig_005489D0(U8, F8), orig_00548E80(U8, F8), orig_00548DF0(U8, F8), orig_00548F70(U8, F8);
u32 __wrap_func_00549030(u32), __wrap_func_005489D0(u32, u32), __wrap_func_005DF450(u32, u32, u32, u32, u32, u32);
#define O1(f, a) f(a, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
#define O2(f, a, b) f(a, b, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
#define O3(f, a, b, c) f(a, b, c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
u32 __real_func_00549030(u32 m) { O1(orig_00549030, m); return m; }
u32 __real_func_005489D0(u32 m, u32 n) { return O2(orig_005489D0, m, n); }
u32 __real_func_005DF450(u32 d, u32 bodies, u32 n, u32 in, u32 f, u32 mode) {
    const u32 m = H + 0x100, m2 = H + 0x140;
    lo(d); lo(bodies); lo(n); lo(in); lo(f); lo(mode);
    side ? __wrap_func_00549030(m) : __real_func_00549030(m); side ? __wrap_func_005489D0(m, n) : __real_func_005489D0(m, n);
    lo(W(m + 8));
    for (u32 i = 0; i < n; i++) {
        O3(orig_00548E80, m, W(bodies + 4 * i) + 16, 0);
        if (i == 0) {   /* an agent's own map */
            side ? __wrap_func_00549030(m2) : __real_func_00549030(m2); side ? __wrap_func_005489D0(m2, 3) : __real_func_005489D0(m2, 3); O3(orig_00548E80, m2, 0x1230, 7); lo(O2(orig_00548DF0, m2, 0x1230)); lo(W(m2 + 8)); lo(W(m2) - H > 0x10000u);
        }
        for (int k = 0; k < 40; k++) lo(O2(orig_00548DF0, m, ask[k]));
        for (u32 k = 0; k <= W(m + 8); k++) lo(W(W(m) + 4 * k));
    }
    lo(W(m + 4) & 0x7FFFFFFFu);
    O2(orig_00548F70, m2, 0xFFFFFFFFu); O2(orig_00548F70, m, 0xFFFFFFFFu);
    return 0;
}
}
int main() {
    if (mmap(PT(H), 0x20000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x872000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    long bad = 0; const long N = 60000;
    for (int i = 0; i < 24; i++) pool[np++] = H + 0x10000 + 0x400 * i;
    for (long i = 0; i < N && bad < 5; i++) {
        const u32 n = rnd() % 4 ? 1 : 1 + rnd() % 7, L = H + 0x200; int any = 0;
        for (u32 k = 0; k < n; k++) { keys[k] = H + 0x1000 + 0x10 * (rnd() % 0x400); W(L + 4 * k) = keys[k]; W(keys[k] + 0x60) = 0; }
        for (u32 k = 0; k < n; k++) if (rnd() % 2) { W(keys[k] + 0x60) = 1; }
        for (u32 k = 0; k < n; k++) any |= W(keys[k] + 0x60);
        for (int k = 0; k < 40; k++) ask[k] = rnd() % 3 ? H + 0x1010 + 0x10 * (rnd() % 0x400) : keys[rnd() % n] + 16;
        u32 cnt[2];
        side = 0; nl = 0; taken[0] = taken[1] = 0; if (any) __real_func_005DF450(1, L, n, 3, 4, 5); cnt[0] = nl;
        side = 1; nl = 0; __wrap_func_005DF450(1, L, n, 3, 4, 5); cnt[1] = nl;
        const u32 own = any ? 2 : 0;   /* the agent's map */
        if (cnt[0] != cnt[1] || memcmp(lg[0], lg[1], 4 * cnt[0]) || held || (n <= 5 && taken[1] != own)) { bad++; printf("FAIL %ld: n %u, log %u %u, held %u, taken %u %u\n", i, n, cnt[0], cnt[1], held, taken[0], taken[1]); held = 0; }
    }
    printf("test_ddmap: %ld calls, %ld wrong\n", N, bad);
    return bad != 0;
}
