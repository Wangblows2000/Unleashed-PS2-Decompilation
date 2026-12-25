/* harness of test_hksolver.sh: random solver calls (typed schemas, accumulators, materials) to the translated 0x5B3F70 with the
 * translated VU0 program and to the native, same memory before, all of it compared after */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <xmmintrin.h>
extern "C" {
#include "dc_vu1.h"
}
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
enum { INFO = HEAP + 0x1000, ACC = HEAP + 0x2000, EL = HEAP + 0x3000, SCH = HEAP + 0x5000, LEN = 0x9000, DAT = 0x8A4000 };
static u32 lg[16384], nl; static int guard_ans;
static u32 rec(u32 a, int n) { for (int i = 0; i < n; i++) if (nl < 16384) lg[nl++] = M32(a + 4 * i); return a; }
static u32 hash(u32 a, int n) { u32 h = 0x811C9DC5u; for (int i = 0; i < n; i += 4) h = (h ^ M32(a + i)) * 16777619u; return h; }
extern "C" {
u32 dc_mips_argsp; u64 dc_mips_qarg[2]; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
dc_vq_t dc_vu0_data[256]; extern const dc_vu1_prog_t dc_vu0_progs[]; extern const unsigned dc_vu0_nprogs;
void dc_vu1_xgkick(dc_vu1_t *, uint32_t) {}
void *mips_resolve_w(u32 a, u32, u32, u32) { printf("test_hksolver: jump to %x\n", a); exit(3); }
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(HEAP + 0x80000 + at); at += n; return p; }
u32 orig_005B3F70(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005B3F70(u32, u32, u32, u32, u32, u32, u32, u32, FF);
u32 func_005B6E50(u32 a, u32, u32, u32, u32, u32, u32, u32, FF) { lg[nl++] = a; return guard_ans; }
void dc_vu0_callms(u32 b) {
    static dc_vu1_t d; u32 pc = b >> 3; int rc = 0;
    memcpy(d.vf, dc_vu0_vf, sizeof d.vf); d.vf[0][0] = d.vf[0][1] = d.vf[0][2] = 0; d.vf[0][3] = 1; memcpy(d.acc, dc_vu0_acc, 16); d.q = dc_vu0_q;
    for (int g = 0; g < 50 && rc >= 0; g++) {
        unsigned k = 0; while (k < dc_vu0_nprogs && !(pc >= dc_vu0_progs[k].addr && pc < dc_vu0_progs[k].addr + dc_vu0_progs[k].num)) k++;
        if (k == dc_vu0_nprogs) break;
        rc = dc_vu0_progs[k].fn(&d, pc); pc = rc;
    }
    if (rc != -1) { printf("test_hksolver: micro program at %x ended with %d\n", b, rc); exit(3); }
    memcpy(dc_vu0_vf[1], d.vf[1], 31 * 16); memcpy(dc_vu0_acc, d.acc, 16); dc_vu0_q = d.q;
}
/* the three functions for whole chains: what they are given, recorded; velocities, elements and vf15 changed */
static void chain(int id, u32 info, u32 st, u32 acc, u32 s, u32 e) {
    lg[nl++] = id; lg[nl++] = info; lg[nl++] = acc; lg[nl++] = s; lg[nl++] = e; rec(st, 2); lg[nl++] = hash(acc, 0x400); rec(e, 8); rec((u32)(uintptr_t)0x8A4B08, 3);
    for (int l = 0; l < 4; l++) { u32 u; memcpy(&u, &dc_vu0_vf[17][l], 4); lg[nl++] = u; memcpy(&u, &dc_vu0_vf[15][l], 4); lg[nl++] = u; }
    for (int i = 0; i < 8; i++) for (int k = 4; k < 11; k++) MF(acc + i * 0x80 + 4 * k) *= 0.75f;
    MF(e) += 1.5f; for (int l = 0; l < 4; l++) { dc_vu0_vf[15][l] = dc_vu0_vf[15][l] * 0.5f + id; dc_vu0_vf[17][l] = 7.0f; }
}
void func_005B2000(u32 a, u32 b, u32 c, u32 d, u32 e) { chain(1, a, b, c, d, e); }
void func_005B2278(u32 a, u32 b, u32 c, u32 d, u32 e) { chain(2, a, b, c, d, e); }
void func_005B2748(u32 a, u32 b, u32 c, u32 d, u32 e) { chain(3, a, b, c, d, e); }
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static int wild;   /* every how many numbers one is the largest, tiny, denormal, a zero or at a limit; 0: none */
static f32 rf(f32 m) { if (wild && rnd() % wild == 0) { static const f32 W[] = {3.4028235e38f, -3.4028235e38f, 1e19f, -1e19f, 3e19f, 1e-19f, -1e-19f, 1.17549435e-38f, 1e-40f, -1e-40f, 0.0f, -0.0f, 1e30f, 1e-30f, 1e6f, 999999.94f, 1000000.06f}; return W[rnd() % 17]; } const u32 r = rnd() % 64; return r == 0 ? 0.0f : r == 1 ? -0.0f : r == 2 ? m : r == 3 ? 1e-20f * m : ((int)(rnd() % 2000001) - 1000000) * 1e-6f * m; }
static f32 rp(f32 m) { return fabsf(rf(m)); }
static u32 sp, still; static long types[32];
static f32 rr(void) { return still ? 0.0f : rf(4); }   /* a row's rest velocity; still: nothing moves, friction 0 / 0 */
static void w(f32 f) { MF(sp) = f; sp += 4; }
static void row3(f32 m, f32 last) { w(rf(m)); w(rf(m)); w(rf(m)); w(last); }
static void head(int t) { *(unsigned char *)PT(sp) = t; types[t]++; }
/* rows overwrite the type byte's float: the low byte of its first number is the type, as in the game */
static void row(int t, f32 m, f32 last) { const u32 a = sp; row3(m, last); *(unsigned char *)PT(a) = t; types[t]++; }
static void pair(int t, int nb) {
    head(t); *(uint16_t *)PT(sp + 2) = rnd(); int a = rnd() % nb, b = rnd() % 12 ? (a + 1 + rnd() % (nb - 1)) % nb : a;
    *(uint16_t *)PT(sp + 4) = a; *(uint16_t *)PT(sp + 6) = b; M32(sp + 8) = rnd(); M32(sp + 12) = rnd(); sp += 16;
}
static int one_schema(int t, int nb) {   /* returns the element words it takes */
    const f32 k = 0.3f; const u32 at = sp; int i;
    switch (t) {
    case 1: pair(1, nb); return 0;
    case 2: head(2); i = 16 * (1 + rnd() % 3); M32(sp + 4) = i; for (int j = 8; j < i; j += 4) M32(sp + j) = rnd(); sp += i; return 0;
    case 3: head(3); M32(sp + 4) = rnd(); sp += 16; return 0;
    case 5: case 0xF: case 0x10: case 0x11: case 0x12: row(t, 1, rr()); row3(1, rp(k)); row3(1, rp(8)); return 1;
    case 6: row(t, 1, rr()); row3(1, rp(k)); row3(1, rf(1)); w(rp(1)); w(rp(1)); w(rf(1)); w(rf(1)); return 1;
    case 7: { row(t, 1, rr()); row3(1, rf(1)); row3(1, rf(1)); f32 a = rf(3), b = rf(3); w(a > b ? a : b); w(a > b ? b : a); w(0); w(0); return 1; }
    case 8: row(t, 1, rr()); row3(1, rf(1)); row3(1, rp(1)); sp -= 0; w(rp(1)); w(0); w(0); w(0); return 2;
    case 9: row(t, 1, rr()); row3(1, rf(1)); row3(1, rp(1)); w(rp(2)); w(-rp(2)); w(rf(1)); w(rp(1)); w(rp(1)); w(0); w(0); w(0); return 3;
    case 0xA: row(t, 1, rr()); row3(1, rf(1)); row3(1, rf(1)); row3(1, rf(1)); return 1;
    case 0xB: row(t, 1, rp(k)); row3(1, rr()); return 1;
    case 0xC: { row(t, 1, rp(k)); row3(1, rr()); f32 a = rf(3), b = rf(3); w(a > b ? a : b); w(a > b ? b : a); w(rp(1)); w(0); return 1; }
    case 0xD: row(t, 1, rp(k)); row3(1, rr()); w(rp(1)); w(0); w(0); w(0); return 2;
    case 0xE: row(t, 1, rp(k)); row3(1, rr()); w(rp(2)); w(-rp(2)); w(rf(1)); w(rp(1)); w(rp(1)); w(0); w(0); w(0); return 3;
    case 0x13: case 0x14: case 0x15: {
        row(t, 1, rr()); row3(1, rp(k)); row3(1, rp(k)); row3(1, rr()); row3(1, rp(k)); row3(1, rp(k)); w(rf(k / 2)); w(still && rnd() % 2 ? 0.0f : rnd() % 3 ? rp(2) : rp(20)); w(0); w(0);
        if (t == 0x13 && rnd() % 2) return 2 + one_schema(rnd() % 2 ? 0x16 : 0x13, nb);
        return t == 0x15 ? 3 : 2;
    }
    case 0x16: row(t, 1, rr()); row3(1, rp(k)); row3(1, rp(k)); row3(1, rr()); row3(1, rp(k)); row3(1, rp(k)); row3(1, rp(k)); row3(1, rr()); w(rf(k / 2)); w(still && rnd() % 2 ? 0.0f : rnd() % 3 ? rp(2) : rp(20)); w(rf(1)); w(0); return 4;
    case 0x17: { const u32 f = sp; for (int j = 0; j < 8; j++) w(rp(1)); *(unsigned char *)PT(f) = t; types[t]++; pair(1, nb); if (rnd() % 2) { sp -= 16; } return 0; }
    case 0x18: row(t, 2, rf(1)); M32(sp) = rnd() % 2; M32(sp + 4) = M32(sp + 8) = M32(sp + 12) = 0; sp += 16; return 0;
    case 0x1A: case 0x1B: { head(t); i = rnd() % 4; *(uint16_t *)PT(sp + 2) = i; M32(sp + 4) = 32; for (int j = 8; j < 32; j += 4) M32(sp + j) = rnd(); sp += 32; return t == 0x1A ? i : 3 * i; }
    case 0x1C: { head(t); i = rnd() % 3; *(uint16_t *)PT(sp + 4) = i; M32(sp + 16) = 48; for (int j = 20; j < 48; j += 4) M32(sp + j) = rnd(); sp += 48; return 6 * i; }
    }
    sp = at; return 0;
}
static const unsigned char SZ[] = {0, 16, 0, 16, 0, 48, 64, 64, 64, 80, 64, 32, 48, 48, 64, 48, 48, 48, 48, 112, 112, 112, 144, 32, 32, 0, 32, 32, 48};
static unsigned char snap[LEN], after[2][LEN], dsnap[0x1000], dafter[2][0x1000];
static u32 vf[32][4]; static long bad, moved;
/* the original, then the native, from the memory that is there; all of it compared */
static int both(long it) {
        memcpy(snap, PT(HEAP), LEN); memcpy(dsnap, PT(DAT), 0x1000);
        u32 r[2], n_[2]; static u32 l[2][16384]; u32 v[2][8];
        for (int p = 0; p < 2; p++) {
            memcpy(PT(HEAP), snap, LEN); memcpy(PT(DAT), dsnap, 0x1000); memcpy(dc_vu0_vf, vf, sizeof vf); nl = 0;
            r[p] = (p ? func_005B3F70 : orig_005B3F70)(INFO, SCH, ACC, EL, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            memcpy(after[p], PT(HEAP), LEN); memcpy(dafter[p], PT(DAT), 0x1000); memcpy(l[p], lg, 4 * nl); n_[p] = nl; memcpy(v[p], dc_vu0_vf[15], 16); memcpy(v[p] + 4, dc_vu0_vf[17], 16);
            if (nl >= 16384) { printf("test_hksolver: too many records\n"); return 5; }
        }
        moved += memcmp(snap, after[0], LEN) != 0;
        if (r[0] != r[1] || n_[0] != n_[1] || memcmp(l[0], l[1], 4 * n_[0]) || memcmp(after[0], after[1], LEN) || memcmp(dafter[0], dafter[1], 0x1000) || memcmp(v[0], v[1], 32)) {
            bad++; printf("call %ld: result %u %u, chain records %u %u%s, vf15/17%s\n", it, r[0], r[1], n_[0], n_[1], n_[0] == n_[1] && !memcmp(l[0], l[1], 4 * n_[0]) ? "" : " differ", memcmp(v[0], v[1], 32) ? " differ" : " equal");
            for (u32 j = 0, k = 0; j < LEN && k < 6; j += 4) if (memcmp(after[0] + j, after[1] + j, 4)) { k++; f32 a, b; memcpy(&a, after[0] + j, 4); memcpy(&b, after[1] + j, 4); printf("  +%X: %.9g (%a) %.9g (%a)\n", j, a, a, b, b); }
            printf("  types:"); if (sp < SCH + 0x3800) for (u32 a = SCH + 16; a < sp; ) { const int t = *(signed char *)PT(a); printf(" %x", t); a += t == 2 ? M32(a + 4) : t < 29 && SZ[t] ? SZ[t] : 0x10000; } printf("\n");
        }
        return 0;
}
/* recorded calls (r4-r7, vf15, then what they point to: 0x200 bytes info, 0x8000 schemas, 0x2000 accumulators, 0x2000 elements) */
static int recorded(const char *name) {
    FILE *f = fopen(name, "rb"); static u32 b[9 + 0x80 + 0x2000 + 0x800 + 0x800]; long it = 0, left = 0; if (!f) return 2;
    while (fread(b, sizeof b, 1, f) == 1) {
        if (b[0] != 0x534F4C56) return 2;
        memset(PT(HEAP), 0, LEN); memcpy(PT(INFO), b + 9, 0x200); const u32 *sc = b + 9 + 0x80, *ac = sc + 0x2000, *el = ac + 0x800;
        u32 n = 4, m = 0; bool ok = true;   /* words of schemas up to the end, accumulators up to type 3 */
        for (;;) { const int t = n < 0x1000 ? ((const signed char *)(sc + n))[0] : -1; if (t == 0) break; const u32 z = t == 2 ? sc[n + 1] : t > 0 && t < 29 ? SZ[t] : 0; if (!z || t >= 0x1A) { ok = false; break; } types[t]++; n += z / 4; }
        while (m < 64 && (ac[32 * m] & 0xFF) != 3) m++;
        if (!ok || m > 30) { left++; continue; }
        memcpy(PT(SCH), sc, 4 * n + 4); memcpy(PT(ACC), ac, 0x80 * m + 0x80 < 0x1000 ? 0x80 * m + 0x80 : 0x1000); memcpy(PT(EL), el, 0x2000); sp = SCH + 4 * n; types[0]++;
        for (int j = 0; j < 0x1000; j += 4) M32(DAT + j) = 0; *(unsigned char *)PT(0x8A4B00) = 1; memset(vf, 0, sizeof vf); vf[0][3] = 0x3F800000u; memcpy(vf[15], b + 5, 16);
        for (int z = 0; z < 2; z++) { _mm_setcsr(z ? _mm_getcsr() | 0x8040 : _mm_getcsr() & ~0x8040u); memcpy(PT(HEAP), z ? snap : PT(HEAP), LEN); if (int rc = both(it)) return rc; }
        it++;
    }
    printf("test_hksolver: %ld recorded calls (%ld left out), %ld differ; schemas:", it, left, bad); for (int t = 0; t < 29; t++) if (types[t]) printf(" %x:%ld", t, types[t]); printf("\n");
    return bad != 0 || !it;
}
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "rb"); const long N = atol(argv[2]); if (!f) return 2;
    const int only = argc > 3 ? strtol(argv[3], 0, 16) : -1;   /* one schema of this type a call, one step */
    static u32 ph[8 + 13]; fread(ph, 4, 13, f); const u32 po = ph[7]; fseek(f, po, 0); fread(ph, 4, 8, f);
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x76D000), 0x138000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fseek(f, ph[1] + 0x76D000 - ph[2], 0); fread(PT(0x76D000), 1, 0xB4000, f);   /* the binary's constants (type sizes, limits, zeros) */
    if (M32(0x820380) != 0x49742400u) return 2;
    fesetround(FE_TOWARDZERO); if (!strchr("0123456789", argv[2][0])) return recorded(argv[2]);
    for (long it = 0; it < N && bad < 3; it++) {
        if (it & 1) _mm_setcsr(_mm_getcsr() | 0x8040); else _mm_setcsr(_mm_getcsr() & ~0x8040u);   /* denormals as on SH-4 / as IEEE */
        still = rnd() % 16 == 0; { static const int W[] = {0, 4, 30, 300}; wild = W[(it >> 4) % 4]; } memset(PT(HEAP), 0, LEN); const int nb = 2 + rnd() % 6;
        for (int i = 0; i < 0x124; i += 4) MF(INFO + i) = rp(1);
        for (int i = 0; i < 6; i++) { const u32 m = INFO + 0x64 + 28 * i; MF(m) = rp(1); MF(m + 4) = rp(1); MF(m + 8) = rp(1); MF(m + 12) = rp(it & 2 ? 1 : 0.1f); }
        MF(INFO) = rnd() % 3 ? rp(0.5f) : rp(4); for (int l = 0; l < 4; l++) MF(INFO + 0x10 + 4 * l) = still ? 0.0f : rf(0.5f);
        const int n = rnd() % 20 ? 1 + rnd() % 4 : -(int)(rnd() % 2); M32(INFO + 0x114) = n; M32(INFO + 0x118) = rnd() % 10 ? 1 + rnd() % 4 : 0;
        if (only >= 0) M32(INFO + 0x114) = M32(INFO + 0x118) = 1;
        for (int i = 0; i < nb; i++) {
            const u32 a = ACC + 0x80 * i; for (int j = 0; j < 0x80; j += 4) MF(a + j) = still && j < 0x30 ? 0.0f : rf(rnd() % 4 ? 2 : 0.01f);
            *(unsigned char *)PT(a) = rnd() % 3; M32(a + 4) = rnd() % 5; if (rnd() % 200 == 0) MF(a + 0x10 + 4 * (rnd() % 7)) = rnd() % 2 ? 2e6f : -3e6f;
            if (rnd() % 8 == 0) for (int j = 0x30; j < 0x40; j += 4) M32(a + j) = 0;
        }
        for (int j = 0; j < 0x80; j += 4) M32(ACC + 0x80 * nb + j) = rnd(); *(unsigned char *)PT(ACC + 0x80 * nb) = 3;
        for (int i = 0; i < 0x400; i += 4) MF(EL + i) = rnd() % 3 ? rp(1) : 0;
        sp = SCH; pair(rnd() % 30, nb); int e = 0, last = 1;
        for (int i = 0, m = rnd() % 24; i < (only >= 0 ? 1 : m) && e < 200; i++) {
            static const unsigned char T[] = {1, 1, 1, 1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 15, 15, 16, 17, 18, 19, 19, 20, 21, 21, 21, 22, 23, 24, 26, 27, 28};
            const int t = only >= 0 ? only : rnd() % 3 ? T[rnd() % sizeof T] : last; e += one_schema(t, nb); last = t;
        }
        types[0]++; M32(sp) = 0;
        if (sp > SCH + 0x3800) { printf("test_hksolver: schemas too long\n"); return 4; }
        for (auto &r : vf) for (u32 &x : r) { f32 v = rf(3); memcpy(&x, &v, 4); }
        vf[0][0] = vf[0][1] = vf[0][2] = 0; vf[0][3] = 0x3F800000u;
        for (int j = 0; j < 0x1000; j += 4) M32(DAT + j) = 0; MF(0x8A4B08) = 1; *(unsigned char *)PT(0x8A4B00) = rnd() % 4 ? 1 : 0; guard_ans = rnd() % 4 ? 0x100 + rnd() % 128 : 0;
        if (int rc = both(it)) return rc;
    }
    printf("test_hksolver: %ld calls, %ld change memory, %ld differ; schemas of each type:", N, moved, bad); for (int t = 0; t < 29; t++) if (t != 4 && t != 25) printf(" %x:%ld", t, types[t]); printf("\n");
    return bad != 0;
}
