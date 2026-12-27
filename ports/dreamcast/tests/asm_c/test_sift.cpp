/* harness of test_sift.sh: bodies in a small room, placed again and again, singly (0x5DDC30) and as islands (0x636AB0), with the real broadphase update, filter and pair
 * handlers' order (dc_island.c, dc_gamefast.c). The two-body handler keeps contact entries as 0x5E0A90 finds them (+0x4C of the collidable); the others only
 * write down what they get. Prints every pair that did something and a sum of the memory: with and without sap_sift the same.
 * Second half: bodies placed through 0x5D1490, some switched off (layer 1, dc_island.c ki_off) and on again by a layer setter; after every round the contact entries
 * must be the pairs of boxes that overlap and may meet, counted one by one. */
#include <algorithm>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <vector>
typedef uint32_t u32; typedef float f32; typedef uint8_t u8; typedef uint16_t u16;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define B(a) (*(volatile u8 *)(uintptr_t)(a))
#define H(a) (*(volatile u16 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
#define G16 u32, u32, u32, u32, u32, u32, u32, u32, FF
#define Z8 0, 0, 0, 0, 0, 0, 0, 0
#define A32(p) ((u32)(uintptr_t)(p))
static u32 seed = 1; static u32 rnd() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static u32 sum = 1; static void L(u32 v) { sum = (sum ^ v) * 16777619u; sum ^= sum >> 15; }
#define BASE 0x30000000u
#define SIZE 0x80000u
enum : u32 { WD = BASE, BP = BASE + 0x600, AL = BASE + 0x740, MON = BASE + 0x780, TK = BASE + 0x7C0, VT = BASE + 0x800, FL = BASE + 0x900, TB = BASE + 0xA00, HO = BASE + 0xC00, KT = BASE + 0xD00, KD = BASE + 0xE00,
             IL = BASE + 0x5000, HB = BASE + 0x6000, E0 = BASE + 0x8000, EN = BASE + 0x10000, STK = BASE + 0x20000, BO = BASE + 0x40000 };
static bool muted; static long made2;
static long made_, lost_, hits_, looked_, refused_;
extern "C" {
u32 dc_px_on; volatile u32 dc_mips_argsp; void dc_px_moved(u32, u32, u32) {} void dc_px_tie(u32, const u32 *) {} int hk_motion_rest(u32, u32, int) { abort(); }
static u8 stk[1 << 16] __attribute__((aligned(16))); u8 *h_frame(unsigned) { return stk + 4096; }
void mips_trap_insn(const char *, const char *f) { printf("trap %s\n", f); exit(1); }
u32 __wrap_func_005DDC30(u32, u32, u32), __wrap_func_00636AB0(G16), __wrap_func_0060A860(G16), __wrap_func_005838C0(u32, u32), __wrap_func_00583840(u32, u32, u32), __wrap_func_00583770(u32, u32, u32, u32), __wrap_func_001EF830(u32, u32, u32);
u32 func_005838C0(u32 a, u32 b) { return __wrap_func_005838C0(a, b); } u32 func_00583840(u32 a, u32 b, u32 c) { return __wrap_func_00583840(a, b, c); }
u32 func_00583770(u32 a, u32 b, u32 c, u32 d) { return __wrap_func_00583770(a, b, c, d); }
/* 32 and more in both lists: any equal pair (either way round) out of both, once each, the rest in order */
u32 __real_func_005838C0(u32 m, u32 l) {
    typedef std::vector<std::pair<u32, u32>> V;
    auto get = [](u32 v) { V r; for (u32 i = 0; i < W(v + 4); i++) r.push_back({ W(W(v) + 8 * i), W(W(v) + 8 * i + 4) }); return r; };
    auto put = [](u32 v, const V &r) { W(v + 4) = r.size(); for (u32 i = 0; i < r.size(); i++) W(W(v) + 8 * i) = r[i].first, W(W(v) + 8 * i + 4) = r[i].second; };
    V a = get(m), b = get(l);
    for (size_t i = 0; i < b.size();) { size_t j = 0; while (j < a.size() && a[j] != b[i] && a[j] != std::make_pair(b[i].second, b[i].first)) j++; if (j < a.size()) a.erase(a.begin() + j), b.erase(b.begin() + i); else i++; }
    put(m, a); put(l, b); return 0;
}
u32 func_005F38D0(G16) { return 0; } u32 func_005F38E0(G16) { return 0; } u32 func_00552AF0(G16) { return 0; }
u32 func_005CABB0(u32, u32 l, u32 n, u32, u32, u32, u32, u32, FF) { for (u32 i = 0; i < n; i++) for (u32 k = 0; k < 32; k += 4) W(W(l + 4 * i) + 0x30 + k) = W(W(l + 4 * i) + 0x100 + k); return 0; }
/* 0x5D1490 */
u32 func_005DF450(u32, u32, u32, u32, u32, u32) { return 0; } u32 func_00637C50(u32, u32) { abort(); } u32 func_005CF460(u32) { return 0; } u32 func_005E3A30(u32, u32) { abort(); } u32 func_005F3800(u32) { abort(); }
u32 __wrap_func_005DE980(u32, u32); u32 func_005B6DC0() { return 0; } u32 func_005EA590(u32) { return 0; } u32 func_005DF060(u32) { return 0; } extern u32 dc_left_late;
u32 func_005DDC30(u32 a, u32 b, u32 c) { return __wrap_func_005DDC30(a, b, c); } u32 __wrap_func_005D1490(u32); void dc_body_place(u32);
u32 __real_func_005D1490(u32 b) { static u32 one; one = b; W(b + 0x30) = 1; W(b + 0x40) = 0; return __wrap_func_005DDC30(A32(&one), 1, W(b + 8)); }
static u32 add(u32 v, u32 h, u32 o) { const u32 n = W(v + 4); if (n >= (W(v + 8) & 0x3FFFFFFF)) { printf("vector full\n"); exit(1); } W(W(v) + 8 * n) = W(h + 12); W(W(v) + 8 * n + 4) = W(o + 12) & ~1u; W(v + 4) = n + 1; return 0; }
u32 func_006091A0(u32, u32 h, u32, u32 o, u32 v, u32, u32, u32, FF) { made_++; if (W(o + 12) & 1) { L(1); L(h); L(o); return 0; } return add(v, h, o); }
u32 func_00609290(u32, u32 h, u32, u32 o, u32 v, u32, u32, u32, FF) { lost_++; if (W(o + 12) & 1) { L(2); L(h); L(o); return 0; } return add(v, h, o); }
u32 func_006090A0(u32 h, u32 o, u32 v, u32, u32, u32, u32, u32, FF) { made_++; return add(v, h, o); }
u32 func_00609120(u32 h, u32 o, u32 v, u32, u32, u32, u32, u32, FF) { lost_++; return add(v, h, o); }
static u32 coll(u32 h) { return h + (u32)(int)(signed char)B(h + 5); }
static u32 h_filt(u32 out, u32, u32 a, u32 b) { looked_++; const u32 v = __wrap_func_001EF830(0, W(a + 0x1C), W(b + 0x1C)); B(out) = v; refused_ += !v; return v; }
static void ent(u32 c, u32 x, u32 id) { const u32 n = W(c + 0x50); if (n >= 32) return; W(W(c + 0x4C) + 8 * n) = id; W(W(c + 0x4C) + 8 * n + 4) = x; W(c + 0x50) = n + 1; }
static u32 idn;
static u32 h_made(u32, u32 p) { const u32 a = coll(W(p)), b = coll(W(p + 4)); if (!muted) printf("+ %x %x\n", a, b); hits_++; if (W(a + 0x50) < 32 && W(b + 0x50) < 32) ent(a, b, ++idn), ent(b, a, idn); return 0; }
static u32 rem(u32 c, u32 x) { const u32 n = W(c + 0x50), e = W(c + 0x4C); for (u32 i = 0; i < n; i++) if (W(e + 8 * i + 4) == x) { const u32 id = W(e + 8 * i); W(e + 8 * i) = W(e + 8 * n - 8); W(e + 8 * i + 4) = W(e + 8 * n - 4); W(c + 0x50) = n - 1; return id; } return 0; }
static u32 h_lost(u32, u32 p) { const u32 a = coll(W(p)), b = coll(W(p + 4)), i = rem(a, b), j = rem(b, a); if (!i != !j) { printf("lists differ\n"); exit(1); } if (i) hits_++; if (i && !muted) printf("- %x %x\n", a, b); return 0; }
static u32 o_made(u32, u32 p) { printf("p+ %x %x\n", W(p), W(p + 4)); hits_++; return 0; }
static u32 o_lost(u32, u32 p) { printf("p- %x %x\n", W(p), W(p + 4)); hits_++; return 0; }
static u32 h_mem(u32 out, u32, u32) { B(out) = 1; return 0; }
static u32 h_back(u32, u32) { return 0; }
void *mips_resolve(u32 a) {
    switch (a) { case 0x1F32E0: return (void *)h_filt; case 0x5E0A90: return (void *)h_lost; case 0x1001: return (void *)h_made; case 0x1002: return (void *)o_made; case 0x1003: return (void *)o_lost; case 0x1004: return (void *)h_mem;
    case 0x1005: return (void *)h_back; case 0x1006: return (void *)__wrap_func_0060A860; }
    printf("resolve %x\n", a); exit(1);
}
void *mips_resolve_w(u32 a, u32, u32, u32) { return (int32_t)(a << 1 | a) < 0 ? PT(a) : mips_resolve(a); }
}
static void box(u32 b, u32 span, u32 size) { for (int k = 0; k < 3; k++) { const u32 l = 0x100000 + rnd() % span * 0x8000, h = l + (1 + rnd() % size) * 0x8000; W(b + 0x30 + 4 * k) = l; W(b + 0x40 + 4 * k) = h; } }
/* second half */
static bool allow(u32 a, u32 b) { return __wrap_func_001EF830(0, W(a + 0x2C), W(b + 0x2C)) & 255; }
static bool over(u32 a, u32 b) { for (int k = 0; k < 12; k += 4) if ((W(a + 0x110 + k) >> 15 | 1) < (W(b + 0x100 + k) >> 15 & 0xFFFE) || (W(b + 0x110 + k) >> 15 | 1) < (W(a + 0x100 + k) >> 15 & 0xFFFE)) return false; return true; }
static bool seen(u32 a, u32 b) {   /* as the broadphase has them */
    static const int at[3][2] = { { 8, 10 }, { 0, 4 }, { 2, 6 } }; const u32 p = HB + 16 * W(a + 0x24), q = HB + 16 * W(b + 0x24);
    for (int k = 0; k < 3; k++) if (H(p + at[k][1]) < H(q + at[k][0]) || H(q + at[k][1]) < H(p + at[k][0])) return false; return true;
}
static bool has(u32 a, u32 b) { for (u32 i = 0; i < W(a + 0x60); i++) if (W(W(a + 0x5C) + 8 * i + 4) == b + 0x10) return true; return false; }
static void layer(u32 b, u32 l, int n, bool ask = true) {   /* func_001FBF60: the new layer, then the world's filter update from where the body stands in the broadphase */
    if (ask) dc_body_place(b); W(b + 0x2C) = l;
    for (int i = 0; i < n; i++) { const u32 o = BO + 0x200 * i; if (o == b) continue; const bool want = seen(b, o) && allow(b, o), is = has(b, o);
        if (want && !is) ent(b + 0x10, o + 0x10, ++idn), ent(o + 0x10, b + 0x10, idn); else if (!want && is) rem(b + 0x10, o + 0x10), rem(o + 0x10, b + 0x10); }
}
static void real_box(u32 b, u32 span, u32 size) { for (int k = 0; k < 12; k += 4) { const u32 l = 0x100000 + rnd() % span * 0x8000, h = l + (1 + rnd() % size) * 0x8000; W(b + 0x100 + k) = l; W(b + 0x110 + k) = h; } }
static long half2(int n, u32 span, u32 size) {
    long bad = 0; const u32 sim = BASE + 0x500;
    W(WD + 8) = sim; W(sim) = VT + 0x100; W(sim + 8) = WD; W(WD + 0x6C) = BASE + 0x700; W(BP + 0xA4) = n; W(VT + 0x100 + 0x28) = 0x636310; const u32 top = n < 30 ? n : 30;
    for (int i = 0; i < n; i++) W(BO + 0x200 * i + 0x60) = 0, W(BO + 0x200 * i + 0x2C) = 1;
    for (int i = 0; i < n; i++) { const u32 b = BO + 0x200 * i; W(b + 8) = WD; W(b + 0x10) = 1; B(b + 0xD8) = rnd() % 3 ? 7 : 6; W(b + 0x2C) = 1; if (B(b + 0x28) != 1) B(b + 0x28) = 1; real_box(b, span, size); __real_func_005D1490(b); if (i < (int)top && rnd() % 2) layer(b, rnd() % 8, top); }
    for (int t = 0; t < 60; t++) {
        const int g = 1 + rnd() % 20, i0 = rnd() % top, together = rnd() % 2; const u32 to = BO + 0x200 * (rnd() % top); u32 at[8]; for (int k = 0; k < 8; k++) at[k] = W(to + 0x100 + 4 * k) + (rnd() % 9) * 0x8000 * (k % 4 < 3);
        for (int k = 0; k < 3; k++) if (at[k + 4] <= at[k]) at[k + 4] = at[k] + 0x8000;
        for (int j = 0; j < g && j < (int)top; j++) {
            const u32 b = BO + 0x200 * ((i0 + j) % top);
            if (together) for (int k = 0; k < 8; k++) W(b + 0x100 + 4 * k) = at[k]; else if (rnd() % 4) real_box(b, span, size);
            if (B(b + 0xD8) == 7 || rnd() % 2) __wrap_func_005D1490(b); else { for (int k = 0; k < 8; k++) W(b + 0x30 + 4 * k) = W(b + 0x100 + 4 * k); W(IL) = b; __wrap_func_00636AB0(0, IL, 1, WD, 0, 0, 0, 0, Z8); }
            if (rnd() % 10 == 0) layer(b, rnd() % 2 ? 1 : rnd() % 8, top);
            if (rnd() % 20 == 0) { const u32 l = rnd() % 8; W(b + 0x2C) = l; __wrap_func_005DE980(sim, BASE + 0x7C0 + 0x20); layer(b, l, top, false); }   /* set by hand: the next step sees it */
            if (rnd() % 40 == 0) { B(b + 0xD8) = B(b + 0xD8) == 7 ? 6 : 7; if (B(b + 0xD8) == 6) { if (W(b + 0x40) < W(b + 0x30)) func_005CABB0(0, (W(IL) = b, IL), 1, 0, 0, 0, 0, 0, Z8); W(IL) = b; __wrap_func_00636AB0(0, IL, 1, WD, 0, 0, 0, 0, Z8); } }   /* moved by the step from now on */
        }
        for (u32 i = 0; i < top; i++) for (u32 j = 0; j < i; j++) { const u32 a = BO + 0x200 * i, b = BO + 0x200 * j; const bool w = over(a, b) && allow(a, b); if (w != has(a, b) || w != has(b, a)) if (bad++ < 2) printf("contact %x %x: %d, wanted %d (round %d)\n", a, b, has(a, b), w, t); }
        memset(PT(STK), 0, 0x20000);
    }
    return bad;
}
int main(int, char **argv) {
    if (mmap(PT(0x870000), 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED || mmap(PT(BASE), SIZE, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    const int worlds = atoi(argv[1]); long bad = 0;
    for (int wo = 0; wo < worlds; wo++) {
        seed = 91 + 1000003u * wo; memset(PT(BASE), 0, SIZE); idn = 0;
        const int n = 2 + rnd() % 80, layers = 1 + rnd() % 7; const u32 span = 20 + rnd() % 300, size = 4 + rnd() % 60;
        W(0x872F58) = AL; W(AL + 12) = W(AL + 0x14) = STK; W(AL + 0x18) = STK + 0x20000; W(AL) = VT; W(0x872F68) = MON; W(MON + 4) = 1; W(0x872F64) = TK; W(TK) = VT; W(VT + 0x20) = 0x1005; W(VT + 0x68) = 0x1004;
        W(0x872F90) = KT; W(KT + 4) = 8; W(KT + 8) = KD;   /* 8 layers: random sets, or one bit each and who meets whom (one way round, as the game has it) */
        const bool bits = rnd() % 3;
        for (int i = 0; i < 8; i++) for (int k = 0; k < 8; k++) W(KD + 32 * i + 4 * k) = bits ? (k == 0 ? 1u << i : k == 4 ? rnd() & rnd() & rnd() & 0xFF : 0) : rnd() % 2 ? 0 : 1u << rnd() % 32;
        W(FL + 8) = VT + 0x40; W(VT + 0x4C) = 0x1F32E0; W(WD + 0x70) = FL; W(WD + 0x54) = BP; W(BP) = VT + 0x80; W(VT + 0x80 + 0x34) = 0x1006; W(WD + 0x58) = TB; W(WD + 0x2FC) = 8000;
        for (int i = 0; i < 64; i++) W(TB + 4 * i) = HO + 16; W(HO + 16) = VT + 0xE0; W(VT + 0xE0 + 12) = 0x1002; W(VT + 0xE0 + 16) = 0x1003;   /* phantoms */
        W(TB + 36) = HO; W(HO) = VT + 0xC0; W(VT + 0xC0 + 12) = 0x1001; W(VT + 0xC0 + 16) = 0x5E0A90;
        W(BP + 0xA0) = HB; for (int k = 0; k < 3; k++) W(BP + 0xAC + 12 * k) = E0 + 0x1000 * k;
        for (int i = 0; i < n; i++) {
            const u32 b = BO + 0x200 * i; W(b + 0x24) = i; B(b + 0x28) = rnd() % 12 ? 1 : 2; B(b + 0x29) = (u8)-0x14; W(b + 0x2C) = rnd() % (layers + 1); W(b + 0x5C) = EN + 0x100 * i; box(b, span, size); W(HB + 16 * i + 12) = b + 0x24;
        }
        for (int k = 0; k < 3; k++) {
            std::vector<std::pair<u32, u32>> v;
            for (int i = 0; i < n; i++) for (int e = 0; e < 2; e++) v.push_back({ e ? (W(BO + 0x200 * i + 0x40 + 4 * k) >> 15) | 1 : W(BO + 0x200 * i + 0x30 + 4 * k) >> 15 & 0xFFFE, (u32)(i << 1 | e) });
            std::stable_sort(v.begin(), v.end(), [](const std::pair<u32, u32> &x, const std::pair<u32, u32> &y) { return x.first < y.first; });
            const u32 l = E0 + 0x1000 * k; static const int at[3][2] = { { 8, 10 }, { 0, 4 }, { 2, 6 } }; H(l + 2) = 0xFFFF; W(l + 4 * (v.size() + 1)) = 0xFFFFFFFFu;
            for (u32 i = 0; i < v.size(); i++) { H(l + 4 * i + 4) = v[i].first; H(l + 4 * i + 6) = v[i].second >> 1; H(HB + 16 * (v[i].second >> 1) + at[k][v[i].second & 1]) = i + 1; }
        }
        for (int t = 0; t < 60; t++) {
            const int g = 1 + rnd() % 12, one = rnd() % 2, far = rnd() % 2, way = rnd() % 2, i0 = rnd() % n; const u32 d[3] = { rnd() % 30 * 0x8000, rnd() % 5 * 0x8000, rnd() % 30 * 0x8000 }; int m = 0;
            for (int j = 0; j < (one ? 3 * g : g) && j < n; j++) {   /* a group that goes together, or anywhere */
                const u32 b = BO + 0x200 * ((i0 + j) % n);
                if (far) box(b, span, size); else for (int k = 0; k < 3; k++) { const u32 s = W(b + 0x30 + 4 * k) + d[k] < 0x100000 + span * 0x8000 ? d[k] : 0u - (W(b + 0x30 + 4 * k) - 0x100000) / 2; W(b + 0x30 + 4 * k) += s; W(b + 0x40 + 4 * k) += s; }
                if (rnd() % 30 == 0) W(b + 0x2C) = rnd() % (layers + 1);   /* another layer, its pairs left as they are: entries that the filter would refuse now */
                W(IL + 4 * m++) = b;
                if (one) { W(IL + 0x800) = b; __wrap_func_005DDC30(IL + 0x800, 1, WD); }
            }
            if (!one) { if (way) __wrap_func_005DDC30(IL, m, WD); else __wrap_func_00636AB0(0, IL, m, WD, 0, 0, 0, 0, Z8); }
            memset(PT(STK), 0, 0x20000); const u32 *p = (const u32 *)PT(BASE); u32 s = sum; for (u32 i = 0; i < SIZE / 4; i++) s = (s ^ p[i]) * 16777619u, s ^= s >> 15; printf("%08x\n", s);
        }
        { const long m = made_, l = lost_, q = looked_, r = refused_, h = hits_; muted = true; bad += half2(n, span, size); muted = false; made2 += made_ - m; made_ = m; lost_ = l; looked_ = q; refused_ = r; hits_ = h; }
    }
    fprintf(stderr, "%ld pairs lost and %ld made, %ld asked at the filter, %ld refused, %ld did something; second half %ld made, %u found by the step, %ld contacts wrong\n", lost_, made_, looked_, refused_, hits_, made2, dc_left_late, bad);
    return bad != 0;
}
