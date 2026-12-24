/* Host test of src/platform/dc_gamecut.c (game behaviour policy): the wraps run against recording stub originals over
 * fake PS2 words (the window 0x00700000-0x01100000 mapped at its own address, as test_gamefast_task.cpp).
 * HUD half rate: random dt sequences conserve the dt sum (delivered + carry == input), never skip twice in a row,
 * run every call during the 360-unit run-in and under every guard, run the call after an outside node rebuild
 * (func_0028E420) but not after one inside the update, skip about half in steady play.
 * Havok GC: the first call runs, every 16th steady-play call runs, page growth >= 2 forces a run (1 does not), calls
 * outside steady play and after a pool change always run. Run by tests/asm_c/test_gamecut.sh (+ negative controls). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define M8(a)  (*(volatile uint8_t *)(uintptr_t)(a))
#define MF(a)  (*(volatile float *)(uintptr_t)(a))
#define HUD_MGR 0x00872C08u
#define HUD_DTO 0x00872F48u
#define GM_MODE 0x0087099Cu
#define GM_MS   0x00872CACu
#define HK_POOL 0x00872F64u
#define GM_PAUSE 0x00873338u
#define PAD_MGR 0x00872CC0u
#define PADM 0x00906000u
#define PADA 0x00906400u
#define PAD0 0x00906500u
#define MGR  0x00900000u
#define DTO  0x00900100u
#define HUD  0x00900200u   /* CsdDisp task; +0x50 -> P50 */
#define HUD2 0x00900300u
#define P50  0x00901000u
#define MS   0x00902000u
#define POOL 0x00903000u
#define POOL2 0x00905000u
#define ARGS u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, float f12, float f13, float f14, \
    float f15, float f16, float f17, float f18, float f19
u32 __wrap_func_003B5FA0(ARGS);
void __wrap_func_003A8470(u32 self);
u32 __wrap_func_0028E420(ARGS);
u32 __wrap_func_0028E300(ARGS);
void __wrap_func_001F0DB0(void);

static int fails;
#define CHECK(c, ...) do { if (!(c)) { if (fails++ < 12) { printf("test_gamecut: FAIL %s:%d ", __func__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } } while (0)
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }

/* ---- stub originals ---- */
static u32 hud_calls, hud_last_this, inner_rebuild, vf02_calls, e420_calls;
static double hud_dt_sum; static float hud_last_dt;
u32 __real_func_003B5FA0(ARGS) {
    (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3;
    (void)f13; (void)f14; (void)f15; (void)f16; (void)f17; (void)f18; (void)f19;
    hud_calls++; hud_last_this = a0; hud_last_dt = f12; hud_dt_sum += f12;
    if (inner_rebuild) __wrap_func_0028E420(a0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);   /* the cast walk */
    return 0x1234;
}
void __real_func_003A8470(u32 self) { (void)self; vf02_calls++; }
static u32 e300_calls;
u32 __real_func_0028E300(ARGS) {
    (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3;
    (void)f12; (void)f13; (void)f14; (void)f15; (void)f16; (void)f17; (void)f18; (void)f19;
    e300_calls++; return a0 ^ 0x33u;
}
u32 __real_func_0028E420(ARGS) {
    (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3;
    (void)f12; (void)f13; (void)f14; (void)f15; (void)f16; (void)f17; (void)f18; (void)f19;
    e420_calls++; return a0 ^ 0x55u;
}
static u32 gc_calls; static int gc_shrink;
void __real_func_001F0DB0(void) { gc_calls++; if (gc_shrink && M32(M32(HK_POOL) + 0xD2C) > 4) M32(M32(HK_POOL) + 0xD2C) -= 1; }

/* ---- HUD ---- */
static void hud_steady(u32 self) {
    M32(HUD_MGR) = MGR; M32(MGR + 0x28) = 4; M16(self + 4) = 0; M32(self + 0x50) = P50; M8(P50 + 0xA40) = 0;
    M32(HUD_DTO) = DTO; MF(DTO + 8) = 0.0f;
    M16(GM_PAUSE) = 0xFFFBu; M32(PAD_MGR) = PADM; M32(PADM + 0x2C0) = PADA; M32(PADA) = PAD0; M32(PAD0 + 8) = 0; M32(PAD0 + 4) = 0xFFFFu;
}
static float rdt(void) { return (float)(8 + rnd() % 56) / 16.0f; }   /* 0.5 .. 3.9375: dyadic, sums exact */
static int hud(u32 self, float dt, int *ran) {   /* 1 = delivered to the original */
    u32 c = hud_calls;
    u32 v = __wrap_func_003B5FA0(self, 0, 0, 0, 0, 0, 0, 0, dt, 0, 0, 0, 0, 0, 0, 0);
    *ran = hud_calls != c;
    if (*ran) CHECK(v == 0x1234 && hud_last_this == self, "return value / this not passed through");
    return *ran;
}
static void test_hud_random(void) {
    for (int seq = 0; seq < 1000; seq++) {
        hud_steady(HUD);
        __wrap_func_003A8470(HUD);
        hud_dt_sum = 0; inner_rebuild = (seq & 3) == 1;
        double in = 0, since = 0; int prev_skip = 0, n = 50 + (int)(rnd() % 450), skips = 0, steady_calls = 0;
        int pending_dirty = 0;
        for (int i = 0; i < n; i++) {
            float dt = rdt(); int ran;
            if (rnd() % 23 == 0) { (rnd() & 1 ? __wrap_func_0028E420 : __wrap_func_0028E300)(P50, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); pending_dirty = 1; }
            const double before = hud_dt_sum;
            since += dt; in += dt;
            hud(HUD, dt, &ran);
            if (since < 360.0) CHECK(ran && hud_last_dt == dt, "run-in call %d skipped or dt changed", i);
            if (pending_dirty) CHECK(ran, "call after an outside node rebuild skipped (seq %d call %d)", seq, i);
            if (ran) pending_dirty = 0;
            if (!ran) { CHECK(!prev_skip, "two skips in a row (seq %d call %d)", seq, i); skips++; }
            if (ran && prev_skip) CHECK(hud_dt_sum - before > dt, "carry not delivered");
            if (since >= 360.0) steady_calls++;
            prev_skip = !ran;
        }
        /* conservation: delivered + the carry still pending == input */
        double pend = 0;
        if (prev_skip) { int ran; float z = 0.0f; hud(HUD, z, &ran); CHECK(ran, "call after a skip not run"); pend = 0; }
        CHECK(hud_dt_sum == in + pend, "dt sum %f != input %f (seq %d)", hud_dt_sum, in, seq);
        if (!inner_rebuild && steady_calls > 40) CHECK(skips * 10 >= steady_calls * 4, "too few skips %d of %d", skips, steady_calls);
        if (inner_rebuild && steady_calls > 40) CHECK(skips * 10 >= steady_calls * 4, "inside rebuilds forced runs (%d of %d)", skips, steady_calls);
    }
}
static void run_in_done(u32 self) {   /* past the 360-unit run-in, no skip pending */
    int ran;
    hud_steady(self); __wrap_func_003A8470(self);
    for (int i = 0; i < 200; i++) hud(self, 2.0f, &ran);
    if (!ran) hud(self, 2.0f, &ran);
}
static void guard(const char *name, void (*set)(void), void (*clr)(void)) {
    int ran;
    run_in_done(HUD);
    set();
    for (int i = 0; i < 64; i++) {
        float dt = rdt();
        hud(HUD, dt, &ran);
        CHECK(ran && hud_last_dt == dt, "guard %s: call %d skipped or dt %f != %f", name, i, hud_last_dt, dt);
    }
    clr();
    int skipped = 0;
    for (int i = 0; i < 8; i++) { hud(HUD, 1.0f, &ran); skipped += !ran; }
    CHECK(skipped == 4, "guard %s: steady play not restored (%d skips)", name, skipped);
}
static void g_mode(void) { M32(MGR + 0x28) = 9; }        static void c_mode(void) { M32(MGR + 0x28) = 4; }
static void g_nomgr(void) { M32(HUD_MGR) = 0; }          static void c_nomgr(void) { M32(HUD_MGR) = MGR; }
static void g_h4(void) { M16(HUD + 4) = 4; }             static void c_h4(void) { M16(HUD + 4) = 0x10; }
static void g_busy(void) { M8(P50 + 0xA40) = 1; }        static void c_busy(void) { M8(P50 + 0xA40) = 0; }
static void g_ovr(void) { MF(DTO + 8) = 0.5f; }          static void c_ovr(void) { MF(DTO + 8) = 0.0f; }
static void g_pause(void) { M16(GM_PAUSE) = 4; }         static void c_pause(void) { M16(GM_PAUSE) = 0; }
static void g_edge(void) { M32(PAD0 + 8) = 0x20; }       static void c_edge(void) { M32(PAD0 + 8) = 0; }
static void test_hud_guards(void) {
    guard("paused", g_pause, c_pause);
    guard("pad press", g_edge, c_edge);
    /* a press one update long is seen on either of the two updates; no pad manager: half rate as before */
    for (int k = 0; k < 2; k++) {
        int r; run_in_done(HUD);
        for (int i = 0; i < k; i++) hud(HUD, 1.0f, &r);
        M32(PAD0 + 8) = 1; hud(HUD, 1.0f, &r); M32(PAD0 + 8) = 0;
        CHECK(r, "one-update press lost (phase %d)", k);
    }
    for (int k = 0; k < 3; k++) {
        int r, sk = 0; run_in_done(HUD);
        if (k == 0) M32(PAD_MGR) = 0; else if (k == 1) M32(PADM + 0x2C0) = 0; else M32(PADA) = 0;
        for (int i = 0; i < 8; i++) { hud(HUD, 1.0f, &r); sk += !r; }
        CHECK(sk == 4, "no pad state %d: %d skips of 8", k, sk);
    }
    guard("mode != 4", g_mode, c_mode);
    guard("no mode manager", g_nomgr, c_nomgr);
    guard("h4 & 4", g_h4, c_h4);
    guard("busy", g_busy, c_busy);
    guard("dt override", g_ovr, c_ovr);
    /* another task than the one vfunc02 started: every call */
    int ran;
    run_in_done(HUD);
    hud_steady(HUD2);
    for (int i = 0; i < 32; i++) { float dt = rdt(); hud(HUD2, dt, &ran); CHECK(ran && hud_last_dt == dt, "other task skipped"); }
    /* a skip, then a guard frame: carry + dt delivered there */
    run_in_done(HUD);
    hud(HUD, 1.5f, &ran); CHECK(!ran, "steady call not skipped");
    M32(MGR + 0x28) = 9; hud(HUD, 0.25f, &ran); M32(MGR + 0x28) = 4;
    CHECK(ran && hud_last_dt == 1.75f, "carry not delivered at a guard frame (%f)", hud_last_dt);
    /* vfunc02 passes through and restarts the run-in */
    u32 v = vf02_calls; __wrap_func_003A8470(HUD); CHECK(vf02_calls == v + 1, "vfunc02 not passed through");
    for (int i = 0; i < 100; i++) { hud(HUD, 3.5f, &ran); CHECK(ran, "run-in after a restart skipped"); }
    /* 28E420 passes through */
    u32 e = e420_calls, r = __wrap_func_0028E420(0x77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    CHECK(e420_calls == e + 1 && r == (0x77u ^ 0x55u), "28E420 not passed through");
    e = e300_calls; r = __wrap_func_0028E300(0x77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    CHECK(e300_calls == e + 1 && r == (0x77u ^ 0x33u), "28E300 not passed through");
}

/* ---- Havok pool GC ---- */
static void gc_play(int on) { M32(GM_MODE) = 4; M32(GM_MS) = MS; M32(MS + 0x1C) = on ? 8 : 5; }
static int gc(void) { u32 c = gc_calls; __wrap_func_001F0DB0(); return gc_calls != c; }
static void test_gc(void) {
    M32(HK_POOL) = POOL; M32(POOL + 0xD2C) = 20; gc_play(1);
    CHECK(gc(), "first call not run");
    for (int round = 0; round < 50; round++) {
        int n = 0;
        for (int i = 0; i < 15; i++) n += gc();
        CHECK(n == 0, "a steady call ran before the 16th (round %d, %d runs)", round, n);
        CHECK(gc(), "16th steady call not run (round %d)", round);
    }
    for (int i = 0; i < 3; i++) gc();
    M32(POOL + 0xD2C) += 1; CHECK(!gc(), "growth of 1 page forced a run");
    M32(POOL + 0xD2C) += 1; CHECK(gc(), "growth of 2 pages did not force a run");
    for (int i = 0; i < 5; i++) CHECK(!gc(), "steady call after a growth run ran");
    gc_play(0); for (int i = 0; i < 40; i++) CHECK(gc(), "call outside play (state 5) skipped");
    gc_play(1); M32(GM_MODE) = 3; for (int i = 0; i < 40; i++) CHECK(gc(), "call outside play (mode 3) skipped");
    gc_play(1); M32(GM_MS) = 0; for (int i = 0; i < 40; i++) CHECK(gc(), "call without the mode object skipped");
    gc_play(1); gc();
    M32(HK_POOL) = POOL2; M32(POOL2 + 0xD2C) = 3; CHECK(gc(), "pool change did not force a run");
    M32(HK_POOL) = 0; CHECK(gc(), "null pool skipped");
    /* random: shrinking GC, random growth; never more than 15 skips in a row, growth >= 2 always runs */
    M32(HK_POOL) = POOL; M32(POOL + 0xD2C) = 30; gc_play(1); gc(); gc_shrink = 1;
    int run_len = 0; u32 base = M32(POOL + 0xD2C);
    for (int i = 0; i < 20000; i++) {
        u32 g = rnd() % 40 == 0 ? 1 + rnd() % 3 : 0;
        M32(POOL + 0xD2C) += g;
        const int grown = (int)(M32(POOL + 0xD2C) - base) >= 2;
        int r = gc();
        if (grown) CHECK(r, "growth %u not run", M32(POOL + 0xD2C) - base);
        if (r) { run_len = 0; base = M32(POOL + 0xD2C); }
        else CHECK(++run_len <= 15, "16 skips in a row");
    }
    gc_shrink = 0;
}

int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_gamecut: cannot map the PS2 window\n"); return 2; }
    test_hud_random();
    test_hud_guards();
    test_gc();
    if (fails) { printf("test_gamecut: %d FAILURES\n", fails); return 1; }
    printf("test_gamecut: PASS (HUD half rate: 1000 random sequences + 8 guards; Havok GC throttle)\n");
    return 0;
}
