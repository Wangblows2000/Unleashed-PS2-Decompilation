/* harness of test_pips.sh. A HUD project of three scenes (some without a mark, some project without a scene) with a node per mark; the player's gauges, the
 * debug bytes and the counts change; between two steps other code sets patterns, the draw marks nodes as calculated, scenes come and go and
 * move in memory. Compared after each step: the gauges' fields, the calls that leave the unit, every cast's state. Not compared: the marks "calculate
 * anew" of a node whose number is the one it had before the step (the original sets it twice). */
#include <initializer_list>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define H 0x01000000u
#define HN 0x40000u
#define U8 u32, u32, u32, u32, u32, u32, u32, u32
#define F8 f32, f32, f32, f32, f32, f32, f32, f32
#define Z8 0, 0, 0, 0, 0, 0, 0, 0
#define FZ 0, 0, 0, 0, 0, 0, 0, 0
#define S0 (H + 0x100)
#define CX (H + 0x1000)
#define SELF (H + 0x200)
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 lg[2][64], nl[2], P_; static int side; static u32 gv[12], ga, sets[2];
static void lo(u32 v) { if (nl[side] < 64) lg[side][nl[side]] = v; nl[side]++; }
extern "C" {
volatile u32 dc_mips_argsp;
unsigned char *h_frame(unsigned n) { static unsigned at; static u8 m[0x400000] __attribute__((aligned(16))); at = (at + n + 31) & ~15u; if (at + n > sizeof m) at = 0; unsigned char *p = m + at; at += n; return p; }
void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); }
static u32 fill(u32 p, u32 g) { lo(1); lo(p); lo(W(g)); lo(W(g + 0xC)); for (u32 i = 4; i < 11; i++) W(g + 4 * i) = gv[i]; return 0; }
int func_00288FB0(u32 a, u32 b) { return strcmp((char *)PT(W(a)), (char *)PT(W(b))); }
int func_00681890(u32 a, u32 b) { return strcmp((char *)PT(a), (char *)PT(b)); }
int func_00288FC0(u32 a, u32 b) { return func_00288FB0(a, b); }
static void *res(u32 a) { if (a == 0x123440) return (void *)fill; if (a == 0x288FB0) return (void *)func_00288FB0; if (a == 0x288FC0) return (void *)func_00288FC0; if (a >= 0x40000000u) return PT(a); fprintf(stderr, "call %x\n", a); abort(); }
void *dc_ic_miss(void *, u32 a) { return res(a); } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return res(a); }
void *mips_resolve(u32 a) { return res(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return res(a); }
u32 func_001ED790(u32 a, u32 b, u32 c) { lo(2); lo(a); lo(b); lo(c); return P_; }
u32 func_00681230(u32 to, u32 fmt, u32 n) { return (u32)sprintf((char *)PT(to), (char *)PT(fmt), n); }
void func_003A3DE0(u32 c) { lo(3); lo(c); } void func_003A4030(u32 c) { lo(4); lo(c); } void func_003A4260(u32 c) { lo(5); lo(c); } void func_003A4430(u32 c) { lo(6); lo(c); }
u32 func_0028DEF0(u32 n, u32, u32) { ga += (n + 31) & ~31u; memset(PT(ga - ((n + 31) & ~31u)), 0, n); return ga - ((n + 31) & ~31u); }
void func_0028DF20(u32 a) { if (a) abort(); }
void func_0027F610(u32) { abort(); }
u32 func_0028DEE0(void) { return 0; } void func_00281F80(void) { abort(); } void func_002863E0(void) { abort(); } void func_002885A0(void) { abort(); } void func_002862A0(u32 r) { if (!--W(r + 8)) abort(); }
/* the memo's originals; its flushes are tested in tests/mem/csdmemo_host.c */
u32 orig_00285930(U8, F8), orig_002859A0(U8, F8), orig_0067B5B0(U8, F8), orig_002843D0(U8, F8), orig_00218A70(U8, F8), orig_00281850(U8, F8), orig_0028ACE0(U8, F8), orig_003A3A80(U8, F8), orig_003A45B0(U8, F8), orig_00286560(U8, F8);
void func_00286560(u32 p, u32 v) { orig_00286560(p, v, 0, 0, 0, 0, 0, 0, FZ); }
u32 __real_func_0067B5B0(u32 a, u32 b, u32 c, u32 d, u32 e, u32, u32, u32, F8) { return orig_0067B5B0(a, b, c, d, e, 0, 0, 0, FZ); }
void __real_func_00285930(u32 a, u32 b, u32 c) { orig_00285930(a, b, c, 0, 0, 0, 0, 0, FZ); } void __real_func_002859A0(u32 a, u32 b, u32 c) { orig_002859A0(a, b, c, 0, 0, 0, 0, 0, FZ); }
void __real_CsdmProject_GetSceneByKey(u32 a, u32 b, u32 c) { orig_002843D0(a, b, c, 0, 0, 0, 0, 0, FZ); }
u32 __real_RbTree_InsertNode_U32KeyScenePtr2(U8, F8) { return 0; } void __real_func_00285CC0(u32, u32, u32, u32) {} void __real_func_00285E60(u32, u32, u32, u32) {}
int __real_func_002173B0(u32, u32) { return 0; } int __real_func_00217440(u32, u32, u32) { return 0; } void __real_func_002178B0(u32, u32) {} void __real_func_002191E0(u32, u32, f32, f32, f32, f32) {}
int func_00286EE0(u32) { return 0; } int func_00286FA0(u32, u32) { return 0; } void func_00287DA0(u32, u32) {} void func_000D1620(u32, f32, f32, f32, f32) {}
void func_00218A70(u32 a, u32 b, u32 c, u32 d) { orig_00218A70(a, b, c, d, 0, 0, 0, 0, FZ); }
void func_00281850(u32 t, f32 v) { sets[1]++; orig_00281850(t, 0, 0, 0, 0, 0, 0, 0, v, 0, 0, 0, 0, 0, 0, 0); }
void func_003A3A80(u32), func_003A45B0(u32), dc_csdmemo_freed(u32, u32), __wrap_func_00285CC0(u32, u32, u32, u32);
extern u32 dc_csd_kept[][2];
}
static const char *sc[3] = {"vital_mp_base", "vital_mp_base_ef", "vital_mp_base_ef02"};
static u32 proj[3], at, no, obj[64], cast[64]; static f32 was[64]; static u32 nms;
static u32 get(u32 n) { const u32 a = at; at += (n + 15) & ~15u; if (at > H + HN) abort(); memset(PT(a), 0, n); return a; }
static u32 str(const char *s) { const u32 a = get(strlen(s) + 1); strcpy((char *)PT(a), s); return a; }
static u32 cp(u32 v) { const u32 r = get(16); W(r) = v; W(r + 8) = 1; W(r + 12) = 0; W(r + 16 - 4) = 0; return r; }
/* a tree { count, root } over n nodes in order */
static u32 grow(const u32 *n, int a, int b, u32 up) { if (a >= b) return 0; const int m = a + rnd() % (b - a); W(n[m] + 8) = up; W(n[m]) = grow(n, a, m, n[m]); W(n[m] + 4) = grow(n, m + 1, b, n[m]); return n[m]; }
static void build(void) {
    at = H + 0x4000 + 16 * (rnd() % 64); no = 0;
    const u32 pr = get(0x40); proj[1] = pr; proj[2] = get(0x40); W(SELF) = rnd() % 50 ? pr : 0; u32 sn[3], ns = 0;
    for (int s = 0; s < 3; s++) {
        if (rnd() % 12 == 0) continue;
        const u32 o = get(0x100), e = get(0x40), tb = get(12 * 12), n = get(0x20); u32 nn[11], c = 0;
        W(o + 0xC) = e; W(e + 0x30) = tb; const u32 last = get(0x40), top = get(0x20); W(last + 0xC) = top;
        for (int i = 0; i < 11; i++) {   /* mp_01 .. mp_06 before vital_01 .. vital_05: the table is sorted */
            if (rnd() % 15 == 0) continue;
            char b[16]; sprintf(b, i < 6 ? "mp_%02d" : "vital_%02d", i < 6 ? i + 1 : i - 5);
            W(tb + 12 * c) = str(b); W(tb + 12 * c + 4) = i / 4; W(tb + 12 * c + 8) = i;
            const u32 mn = get(0x20), node = get(0x68), t = get(0x20), x = get(0x140), q = get(0x44), pat = get(0x48), q4 = get(0x10), res_ = get(0x24), idx = get(16), crop = get(20 * 5);
            W(mn + 0xC) = i / 4; W(mn + 0x10) = i; W(mn + 0x18) = cp(node); W(node + 0x34) = t; W(t + 0xC) = x; W(t + 0x10) = q; W(q + 0xC) = pat; if (rnd() % 10) W(q + 0x40) = q4; W(q4 + 0xC) = res_;
            W(pat + 4) = rnd() % 10 != 0; W(pat) = rnd(); W(pat + 0x3C) = 2 + rnd() % 3; W(pat + 0x40) = idx; W(res_ + 0x20) = crop;
            for (int k = 0; k < 4; k++) W(idx + 4 * k) = rnd() % 8 ? rnd() % 5 : -1u;
            for (int k = 0; k < 25; k++) F(crop + 4 * k) = (f32)(rnd() % 256) / 256.0f; for (int k = 0; k < 5; k++) W(crop + 20 * k) = rnd() % 4;
            for (int k = 0; k < 0x140; k += 4) W(x + k) = 0; W(x + 0x84) = last; W(x + 0x80) = no && rnd() % 2 ? obj[rnd() % no] : 0;
            if (W(x + 0x80) && W(W(x + 0x80) + 0x84) != last) W(x + 0x80) = 0;
            cast[no] = t; obj[no++] = x; nn[c++] = mn;
        }
        W(e + 0x2C) = c; W(o + 0xD8) = 0; W(o + 0xD4) = c; W(o + 0xD8) = grow(nn, 0, c, o + 0xD8);
        W(n + 0xC) = str(sc[s]); W(n + 0x14) = cp(o); sn[ns++] = n;
    }
    W(pr + 0x10) = ns; W(pr + 0x14) = grow(sn, 0, ns, pr + 0x14);
}
static int kept_ok(u32 lo_, u32 hi) { for (int i = 0; i < 36; i++) if (dc_csd_kept[i][1] > 1 && dc_csd_kept[i][1] - lo_ < hi - lo_) return 0; return 1; }
int main(int c, char **v) {
    if (mmap(PT(H), HN, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 a : {0x761000u, 0x7F0000u, 0x871000u, 0x872000u, 0x873000u}) if (mmap(PT(a), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    W(0x872C7C) = H; W(0x872C80) = HN;
    strcpy((char *)PT(0x7F0438), "vital_%02d"); strcpy((char *)PT(0x7F04A0), "mp_%02d");
    for (int i = 0; i < 3; i++) { const u32 a = 0x7F03E8 + (i == 0 ? 0 : i == 1 ? 0x18 : 0x38); strcpy((char *)PT(a), sc[i]); W(0x761570 + 4 * i) = W(0x761580 + 4 * i) = a; }
    const long N = c > 1 ? atol(v[1]) : 20000; long bad = 0, worlds = 0; static u8 m0[HN], m1[HN];
    W(S0 + 0x50) = CX; W(CX + 0x86C) = SELF; W(H + 0x300 + 0x1C) = H + 0x340; W(H + 0x340 + 0x144) = W(H + 0x340 + 0x13C) = 0x123440;
    build();
    for (long i = 0; i < N && bad < 5; i++) {
        if (rnd() % 60 == 0) {   /* another HUD, the old one's memory is freed: in one piece or by blocks */
            worlds++; if (rnd() % 2) dc_csdmemo_freed(H + 0x4000, H + HN); else for (u32 a = H + 0x4000; a < H + HN; a += 0x100) dc_csdmemo_freed(a, a + 0x100);
            if (!kept_ok(H + 0x4000, H + HN)) { printf("FAIL %ld: a cast of freed memory kept\n", i); return 1; }
            build();
        }

        *(u8 *)PT(0x877F70 - 0x6364) = rnd() % 2; *(u8 *)PT(0x877F70 - 0x6360) = rnd() % 2;
        *(u8 *)PT(0x877F70 - 0x4B20) = rnd() % 30 == 0; *(u8 *)PT(0x877F70 - 0x4B18) = rnd() % 30 == 0; W(0x877F70 - 0x4B1C) = rnd() % 8; W(0x877F70 - 0x4B14) = rnd() % 8; W(0x877F70 - 0x5028) = rnd();
        if (rnd() % 20 == 0) W(SELF) = proj[rnd() % 3];   /* no project, or one without scenes, while the other's memory stays */
        P_ = rnd() % 40 ? H + 0x300 : 0; if (rnd() % 20 == 0) W(CX + 0xA4C) = rnd() % 3 ? 5 : 11;
        for (int k = 4; k < 11; k++) if (rnd() % 8 == 0) { const f32 f = (f32)(rnd() % 1000) * 0.5f; memcpy(&gv[k], &f, 4); if (k == 7) gv[k] = rnd() % 7 - (rnd() % 10 == 0); if (k == 10) gv[k] = rnd() % 3; }
        for (int k = rnd() % 3; k--;) if (no) { const u32 x = obj[rnd() % no]; W(x + 0x7C) |= rnd() & 0x180040; if (W(x + 0x84)) W(W(x + 0x84) + 8) = 1, W(W(W(x + 0x84) + 0xC) + 8) = 1, W(W(W(x + 0x84) + 0xC) + 0x38) = 0; }
        /* other code sets a mark's number; an animation moves the applied one, with its picture; or the set number is given up */
        if (rnd() % 3 == 0 && no) {
            const u32 k = rnd() % no, x = obj[k], q = W(cast[k] + 0x10), how = rnd() % 4; const f32 f = (f32)((rnd() % 4) * 10001);
            if (W(x + 0x78)) {
                if (how < 2) orig_00281850(cast[k], 0, 0, 0, 0, 0, 0, 0, f, 0, 0, 0, 0, 0, 0, 0);
                else if (how == 2) { F(x + 0x40) = f; if (W(q + 0x40)) orig_0028ACE0(x, W(q + 0xC), W(W(q + 0x40) + 0xC), 0, 0, 0, 0, 0, FZ); }
                else W(x + 0x74) ^= 0x40;
            }
        }
        for (u32 k = 0; k < no; k++) was[k] = W(obj[k] + 0x74) & 0x40 ? F(W(obj[k] + 0x78) + 0x18) : -1.0f;
        const int which = rnd() % 2; const u32 a0 = at; memcpy(m0, PT(H), HN);
        for (side = 0; side < 2; side++) {
            memcpy(PT(H), m0, HN); nl[side] = 0; ga = a0;
            if (side) which ? func_003A45B0(S0) : func_003A3A80(S0); else which ? orig_003A45B0(S0, 0, 0, 0, 0, 0, 0, 0, FZ) : orig_003A3A80(S0, 0, 0, 0, 0, 0, 0, 0, FZ);
            if (!side) { memcpy(m1, PT(H), HN); }
        }
        int f = nl[0] != nl[1] || memcmp(lg[0], lg[1], 4 * (nl[0] < 64 ? nl[0] : 64)) ? 1 : 0;
        if (memcmp(m1 + 0x1000, PT(CX), 0x1000)) f |= 2;
        for (u32 k = 0; k < no; k++) {
            const u32 x = obj[k]; const u32 *o = (u32 *)(m1 + (x - H)); const volatile u32 *n = (u32 *)PT(x);
            const u32 po = o[0x78 / 4], pn = n[0x78 / 4];
            if (!po != !pn || (po && memcmp(m1 + (po - H), PT(pn), 0x3C))) f |= 4;
            for (u32 j = 0; j < 0x140; j += 4) {
                if (j == 0x78 || j == 0x7C) continue;
                if (j >= 0x98 && j < 0x13C && !o[0x94 / 4]) continue;   /* + 0x94 points to the picture + 0x138: without one, it and the corners are not used */
                if (o[j / 4] != n[j / 4]) f |= 8;
            }
            if ((o[0x7C / 4] ^ n[0x7C / 4]) & ~0x180040u || (o[0x7C / 4] & ~n[0x7C / 4])) f |= 16;
            if (pn && (n[0x74 / 4] & 0x40) && F(pn + 0x18) != was[k]) { if (n[0x7C / 4] & 0x180040 || W(W(x + 0x84) + 8) || !W(W(W(x + 0x84) + 0xC) + 0x38)) f |= 32; }
        }
        if (f) { bad++; printf("FAIL %ld (row %d): %x\n", i, which, f); }
        /* blocks taken by the native side stay in place */
        at = ga;
        if (at > H + HN - 0x4000) { dc_csdmemo_freed(H + 0x4000, H + HN); build(); }
    }
    printf("test_pips: %ld steps, %ld HUDs, %u numbers set by the native side, %ld wrong\n", N, worlds, sets[1], bad);
    return bad != 0;
}
