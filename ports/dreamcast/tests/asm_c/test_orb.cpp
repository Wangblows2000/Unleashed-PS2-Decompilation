/* Host part of tests/asm_c/test_orb.sh: src/platform/dc_orb.c against the translated originals 003D32F0 (draw) and 003D2BD0 (update) with their call
 * trees, at their own addresses.  Draw: the packets the original sends, quad for quad, without those with all corners at w <= 0, in the same order between the
 * same state calls (each stub leaves a tag with its arguments).  (With the
 * trail's thinning switched off: test_orb.sh.  "picture": as it is, the light of both sides at every quad of the original's.)  Update: several in a row; the ray's answer follows from what it is asked. */
#include <initializer_list>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <ucontext.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
#define M16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define PTR(a) ((void *)(uintptr_t)(a))
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define SELF 0x00C00000u
#define CAM 0x00C04000u
#define PLAYER 0x00C05000u
#define GCTX 0x00C08000u
#define TAGS 0x00C10000u
#define PKT 0x00C18000u
#define RSZ 0x00080000u
static long rays[2], handed; static int side;
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *f, u32 t) { printf("bad jump %s %08x\n", f, t); abort(); }
void mips_trap_insn(const char *i, const char *f) { printf("trap %s %s\n", i, f); abort(); }
void dc_mips_cache_line(u32) {}
u32 func_003D32F0(u32), __wrap_func_003D32F0(u32), func_003D2BD0(u32, f32), __wrap_func_003D2BD0(u32, f32);
u32 func_00537B60(u32, u32), Matrix4_Multiply(u32, u32, u32);
u32 func_005184C0(u32 a, u32 b, u32 c) { return Matrix4_Multiply(a, b, c); }
u32 __wrap_func_00537B60(u32 a, u32 b) { return func_00537B60(a, b); }
u32 __real_func_003D32F0(u32 a) { handed++; return func_003D32F0(a); }
u32 __real_func_003D2BD0(u32 a, f32 r) { handed++; return func_003D2BD0(a, r); }
static u32 mark(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0) {
    const u32 ch = GCTX + (M16(GCTX + 4) << 6), t = M32(ch + 0x24);
    M32(t) = 0xFFFF0000u | id; M32(t + 4) = ((a * 31 + b) * 31 + c) * 31 + d; M32(t + 8) = M32(t + 12) = 0; M32(ch + 0x24) = t + 16;
    return id * 1000 + a;
}
u32 func_000DAB50(u32 a) { return mark(1, a); }
u32 func_00525660(u32 a) { return mark(2, a); }
u32 func_00525710(u32 a, u32 b, u32 c, u32 d) { return mark(3, a, b, c, d); }
u32 func_00527F50(u32 a, u32 b, u32 c, u32 d) { return mark(4, a, b, c, d); }
u32 func_00528130(u32 a) { return mark(5, a); }
u32 func_00527EB0(u32 a) { return mark(6, a); }
u32 func_000DA6D0(u32 a, u32 b, u32 c, u32 d) { return mark(7, a, b, c, d); }
u32 func_000DA3B0(u32 a) { return mark(8, a); }
u32 func_005256E0(u32 a, u32 b) { return mark(9, a, b); }
u32 func_00526050(u32 a, u32 b, u32 c, u32 d) { M32(0x00873DC0u) = a; M32(0x00873DD8u) = 6; M32(0x00873DCCu) = 0; return mark(10, a, b, c, d); }
u32 func_005267A0(void) { if (M32(0x00873DCCu)) { func_00537B60(GCTX, M32(0x00873DCCu)); M32(0x00873DCCu) = 0; } return mark(11); }
static u32 *const calls = (u32 *)0x00C06000u;
static void note(u32 v) { calls[0]++; calls[1] = calls[1] * 31 + v; }
u32 func_0024EFD0(f32 v) { note(v == 1.0f ? 1 : 91); return 0; }
u32 func_0024F030(f32 v) { note(v == 1.0f ? 2 : 92); return 0; }
u32 func_002C5C30(u32 a, u32 b, u32 c, u32 d) { note(a ^ b ^ c ^ d); return 0; }
u32 func_001F2790(u32 w, u32 o1, u32 o2, u32 from, u32 to, u32 mask) {
    rays[side]++; if (M32(to + 12) != 0x0084A2C0u) { printf("vector\n"); abort(); }
    u32 h = w * 7 + mask; for (int i = 0; i < 3; i++) h = (h ^ M32(from + 4 * i)) * 0x9E3779B1u + M32(to + 4 * i);
    MF(o1) = MF(o2) = 5.0f;
    return (h >> 13) % 5 == 0;
}
u32 __real_func_00101AB0(u32, u32, u32, u32) { abort(); }
u32 func_00539F80(u32, u32, u32) { return 0; }
u32 func_0051E4E0(u32, u32) { abort(); } u32 func_00536840(u32, u32) { abort(); }
u32 cam_get(u32 a) { if (a != CAM) abort(); return CAM + 0x100; }
void *mips_resolve(u32 t) { if (t != 0x00123450u) abort(); return (void *)cam_get; }
void *mips_resolve_w(u32 t, u32, u32, u32) { return mips_resolve(t); }
/* dc_particle.c's other functions: not reached */
#define NO(r, f) r f() { abort(); }
#define A16 u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
NO(u32, func_000FFD20) NO(u32, func_000FF6E0) NO(u32, __real_func_00101890) NO(u32, __real_func_00101610) NO(u32, __real_func_00101120) NO(u32, func_000D6BD0) NO(u32, func_000D6C10) NO(u32, func_00104DB0)
NO(u32, func_001053F0) NO(u32, func_005187D0) NO(u32, __wrap_func_00518850) NO(f32, func_0067B090) NO(u32, func_00104E30) NO(u32, dc_emit_late) NO(void, dc_emit_now) NO(u32, __real_func_00101E20)
}
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rr(f32 a, f32 b) { return a + (b - a) * (f32)(rnd() % 100003) / 100003.0f; }
static u8 s0[RSZ], s1[RSZ], s2[RSZ], g0[0x2000], g1[0x2000], g2[0x2000];
static void save(u8 *r, u8 *g) { memcpy(r, PTR(SELF), RSZ); memcpy(g, PTR(0x00872000u), 0x2000); }
static void load(const u8 *r, const u8 *g) { memcpy(PTR(SELF), r, RSZ); memcpy(PTR(0x00872000u), g, 0x2000); }
static u32 out[2][100000], on[2]; static long quads, hidden, tags[2];
struct sprite { f32 x, y, half, c[3]; }; static sprite sp[2][2000]; static int sn[2], pict;   /* pixels */
static void sprite_of(int k, const u32 *mtx, const u32 *v0, const u32 *rgba) {   /* v0: the first corner */
    f32 m[16], h; memcpy(m, mtx, 64); memcpy(&h, v0 + 1, 4); if (m[15] <= 0.3f || sn[k] == 2000) return;
    sprite &s = sp[k][sn[k]++]; s.x = m[12] / m[15] * 320; s.y = m[13] / m[15] * 240; s.half = fabsf(h) * 1.7f * 240 / m[15];
    for (int c = 0; c < 3; c++) s.c[c] = rgba[c] / (M32(0x00873DDCu) ? 128.0f : 255.0f) * rgba[3] / 128.0f;
}
static double err[2][2], errs[2]; static long pts[2], shown[2][2];
static void picture(int many) {   /* the framebuffer's sums, saturated */
    for (int k = 0; k < 2; k++) shown[many][k] += sn[k];
    for (int i = 0; i < sn[0]; i++) {
        const sprite &at = sp[0][i]; if (fabsf(at.x) > 320 || fabsf(at.y) > 240 || at.half < 1.6f) continue;
        for (int o = 0; o < 2; o++) {
            const f32 x = at.x + (o ? 0.6f * at.half : 0), y = at.y; f32 I[2][3] = {{0}};
            for (int k = 0; k < 2; k++) for (int j = 0; j < sn[k]; j++) { const sprite &q = sp[k][j]; const f32 d = 1 - ((q.x - x) * (q.x - x) + (q.y - y) * (q.y - y)) / (q.half * q.half); if (d > 0) for (int c = 0; c < 3; c++) I[k][c] += q.c[c] * d * d; }
            for (int c = 0; c < 3; c++) { const double e = fabs(fminf(1, I[0][c]) - fminf(1, I[1][c])); pts[many]++; errs[many] += e; if (e > err[many][0]) err[many][0] = e; }
        }
    }
}
static void put(int k, const void *p, u32 words) { if (on[k] + words > 100000) abort(); memcpy(out[k] + on[k], p, 4 * words); on[k] += words; }
/* the tags as a list of marks and quads {matrix, 4 x (x y z, r g b a, u v)}; hidden ones left out */
static int flat(int k, const u8 *r) {
    on[k] = 0; sn[k] = 0; u32 mtx[16] = { 0 };
    for (const u8 *t = r + (TAGS - SELF); *(u32 *)t != 0x5A5A5A5Au; t += 16) {
        const u32 *T = (const u32 *)t;
        if (T[0] >> 16 == 0xFFFF) { put(k, t, 2); continue; }
        tags[k]++;
        const u32 *w = (const u32 *)(r + ((T[1] & 0x0FFFFFFFu) - SELF)), n = 4 * (T[0] & 0xFFFF);
        if (w[0] == 0x5155u) {
            if (n != 24 + 20 * w[1] || !w[1]) return printf("size of a packet\n"), 0;
            for (u32 i = 0; i < w[1]; i++) {
                const u32 *q = w + 24 + 20 * i, co[4] = { q[16] & 255, q[16] >> 8 & 255, q[16] >> 16 & 255, q[16] >> 24 }; sprite_of(k, q, w + 4, co); if (!co[3]) continue; put(k, q, 16);
                for (int j = 0; j < 4; j++) { u32 v[9]; f32 uv[2], o[2]; memcpy(v, w + 4 + 3 * j, 12); for (int l = 0; l < 4; l++) v[3 + l] = q[16] >> 8 * l & 255; memcpy(uv, w + 16 + j, 4); memcpy(uv + 1, w + 20 + j, 4); memcpy(o, q + 17, 8); uv[0] += o[0]; uv[1] += o[1]; memcpy(v + 7, uv, 8); put(k, v, 9); }
            }
        } else if (n == 20 && w[3] == 0x6C0401FCu) memcpy(mtx, w + 4, 64);
        else if (n == 4 && w[0] == 0x03000000u) continue;
        else if (w[3] >> 16 == 0x6C0E) {
            if (w[4] != 4 || w[7] != 832 || w[8] != 0x8004u || w[9] != 0x30024000u || w[10] != 0x412u) return printf("another vertex packet\n"), 0;
            f32 m[16]; memcpy(m, mtx, 64); int h = 1;
            for (int j = 0; j < 4; j++) { f32 v[3]; memcpy(v, w + 12 + 12 * j, 12); h &= ((v[0] * m[3] + v[1] * m[7]) + v[2] * m[11]) + m[15] <= 0.0f; }
            if (h) { hidden++; continue; }
            if (!w[19]) continue;   /* light of no strength */
            quads++; sprite_of(k, mtx, w + 12, w + 16); put(k, mtx, 16);
            for (int j = 0; j < 4; j++) { const u32 *v = w + 12 + 12 * j; put(k, v, 3); put(k, v + 4, 4); put(k, v + 8, 2); }
        } else return printf("tag of %u words, %08x %08x\n", n, w[0], w[3]), 0;
    }
    return 1;
}
static int run(int argc, char **argv) {
    char nm[] = "/tmp/toXXXXXX"; int fd = mkstemp(nm); unlink(nm); if (ftruncate(fd, WSZ)) return 2;
    for (u32 at : { WLO, 0x30000000u + WLO }) if (mmap(PTR(at), WSZ, 3, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0) != PTR(at)) { printf("map\n"); return 2; }
    dc_vu0_vf[0][3] = 1.0f; pict = argc > 2;
    const struct { u32 a, v; } K[] = { { 0x008701B8u, 0x3EB33333u }, { 0x00870310u, 0x3EE66666u }, { 0x0087046Cu, 0x3DCCCCCDu }, { 0x00870474u, 0x3DB33333u }, { 0x008700A4u, 0x358637BDu } };
    for (auto &k : K) M32(k.a) = k.v;
    MF(0x008701DCu) = 1.7f; MF(0x00870470u) = 0.09f; MF(0x008702E8u) = 1.3f; MF(0x00870478u) = 1.35f; MF(0x007F32F4u) = 1.0f; M32(0x007F32FCu) = 0x0084A2C0u;
    for (int j = 0; j < 16; j++) MF(0x00891300u + 4 * j) = 0.999f - 0.0038f * (f32)(j * 16);
    const u32 N = argc > 1 ? atoi(argv[1]) : 6000; long bad = 0, ended = 0, reached = 0;
    for (u32 seed = 1; seed <= N && bad < 5; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull; const int draw = seed & 1; h_sp = 0;
        memset(PTR(SELF), 0, RSZ); memset(PTR(0x00872000u), 0, 0x2000); memset(PTR(TAGS), 0x5A, 0x8000); memset(PTR(PKT), 0xA5, RSZ - (PKT - SELF));
        const f32 w = rr(5, 60), ay = rr(-3, 3), ax = rr(-1, 1);
        f32 cx[3] = { rr(-200, 200), rr(-20, 50), rr(-200, 200) };
        const int odd = !(rnd() & 31);
        M32(CAM) = CAM + 0x40; M32(CAM + 0x40 + 0x24) = 0x00123450u; M32(0x00872CACu) = CAM;
        { f32 m[16] = { cosf(ay), sinf(ax) * sinf(ay), cosf(ax) * sinf(ay), 0, 0, cosf(ax), -sinf(ax), 0, -sinf(ay), sinf(ax) * cosf(ay), cosf(ax) * cosf(ay), 0, 0, 0, 0, 1 };
          for (int l = 0; l < 3; l++) m[12 + l] = -(m[l] * cx[0] + m[4 + l] * cx[1] + m[8 + l] * cx[2]); memcpy(PTR(CAM + 0x100), m, 64);
          f32 p[16] = { 1.3f, 0, 0, 0, 0, 1.7f, 0, 0, 0, 0, 1.0f, -1, 0, 0, -1.0f, 0 }; memcpy(PTR(0x0089C6E0u), p, 64); }
        const u32 want = 1 + rnd() % (pict && (rnd() & 1) ? 20 : 5); const f32 fields = rnd() % 16 ? 1 + rnd() % 4 : 10;   /* an update */
        M32(0x00872F48u) = PLAYER; M32(PLAYER + 0x170) = 0x00777000u; M32(0x00872FACu) = rnd(); for (int c = 0; c < 3; c++) MF(PLAYER + 0xF0 + 4 * c) = cx[c] + rr(-8, 8);
        M8(0x00873544u) = rnd() % 16 != 0; MF(0x007F32E0u) = 0; MF(0x007F32E4u) = -0.5f; MF(0x007F32E8u) = 0;
        for (u32 i = 0; i < 32; i++) for (u32 k = 0; k < 4; k++) { const u32 v = SELF + 0x50 + 0x1D0 * i + 0x110 + 0x18 * k; MF(v) = k & 1; MF(v + 4) = k >> 1; }
        for (u32 q = 0; q < want; q++) {
            const u32 e = SELF + 0x50 + 0x1D0 * (rnd() % 32); f32 p[3] = { MF(PLAYER + 0xF0) + rr(-w, w), MF(PLAYER + 0xF4) + rr(-3, 6), MF(PLAYER + 0xF8) + rr(-w, w) };
            if (!(rnd() % 6)) for (int c = 0; c < 3; c++) p[c] = MF(PLAYER + 0xF0 + 4 * c) + rr(-0.15f, 0.15f);
            f32 t[3] = { p[0], p[1], p[2] }, to[3] = { rr(-1, 1), rr(-1, 1), rr(-1, 1) }; const f32 step = 0.0875f / 1.8f * rr(0, 1);   /* a trail */
            for (int j = 0; j < 16; j++) { for (int c = 0; c < 3; c++) { MF(e + 16 * j + 4 * c) = t[c]; t[c] += step * to[c]; to[c] += rr(-0.3f, 0.3f); } MF(e + 0x180 + 4 * j) = rnd() & 1 ? rr(0, 1) : 0.1f * (rnd() % 3); }
            for (int c = 0; c < 3; c++) MF(e + 0x160 + 4 * c) = p[c], MF(e + 0x170 + 4 * c) = rr(-9, 9);
            MF(e + 0x1C0) = rr(0, 3); MF(e + 0x1C4) = rr(1, 9); M8(e + 0x1C9) = rnd() % 8 ? 1 + rnd() % 3 : 0; M8(e + 0x1C8) = 1 + rnd() % 3 + 16 * (rnd() & 1);
            if (odd) { if (rnd() & 1) M8(e + 0x1C8) = 4; else MF(e + 0x128) = 0.5f; }
        }
        M32(0x00873F48u) = GCTX; M16(GCTX + 4) = rnd() % 3; const u32 ch = GCTX + (M16(GCTX + 4) << 6);
        M32(ch + 0x24) = TAGS; M32(ch + 0x2C) = PKT; M32(ch + 0x44) = rnd() & 1; M32(0x00873DDCu) = rnd() & 1;
        const u32 steps = 1 + rnd() % 40;
        save(s0, g0);
        for (side = 0; side < 2; side++) {
            volatile u8 *room = (volatile u8 *)__builtin_alloca(4 + 4 * (seed & 15)); room[0] = 0;
            h_sp = 0; if (side) load(s0, g0);
            if (draw) { if (side) __wrap_func_003D32F0(SELF); else func_003D32F0(SELF); }
            else for (u32 i = 0; i < steps; i++) { h_sp = 0; if (side) __wrap_func_003D2BD0(SELF, fields); else func_003D2BD0(SELF, fields); }
            save(side ? s2 : s1, side ? g2 : g1);
        }
        int diff = 0;
        if (draw) {
            if (!flat(0, s1) || !flat(1, s2)) diff = 1;
            else if (pict) picture(want > 5);
            else if (on[0] != on[1] || memcmp(out[0], out[1], 4 * on[0])) { diff = 2; u32 k = 0; while (k < on[0] && out[0][k] == out[1][k]) k++; if (!bad) printf("words %u %u, first %u: %08x %08x\n", on[0], on[1], k, out[0][k], out[1][k]); }
            for (u8 *r : { s1, s2 }) memset(r + (GCTX - SELF), 0, RSZ - (GCTX - SELF));
        } else { reached += *(u32 *)(s1 + 0x6000); }
        if (memcmp(s1, s2, RSZ) || memcmp(g1, g2, 0x2000)) {
            diff |= 4; u32 k = 0; while (k < RSZ && s1[k] == s2[k]) k++; k &= ~3u;
            if (bad < 3 && k < RSZ) printf("memory +%x (orb %x): %08x %08x\n", k, (k - 0x50) % 0x1D0, *(u32 *)(s1 + k), *(u32 *)(s2 + k));
            if (bad < 3) for (u32 g = 0; g < 0x2000; g += 4) if (*(u32 *)(g1 + g) != *(u32 *)(g2 + g)) printf("global %x: %08x %08x\n", 0x00872000u + g, *(u32 *)(g1 + g), *(u32 *)(g2 + g));
        }
        if (diff) { if (bad < 3) printf("seed %u draw %d steps %u: difference %d\n", seed, draw, steps, diff); bad++; }
    }
    if (pict) {
        for (int k = 0; k < 2; k++) { errs[k] /= pts[k] ? pts[k] : 1; if (err[k][0] > (k ? 0.3 : 0.06) || errs[k] > 0.002) bad++; }
        printf("test_orb: picture: up to 5 orbs: %ld quads -> %ld, light off by %.4f at most, %.5f on average; up to 20: %ld -> %ld, %.4f, %.5f\n", shown[0][0], shown[0][1], err[0][0], errs[0], shown[1][0], shown[1][1], err[1][0], errs[1]);
    }
    printf("test_orb: %s, %u cases, %ld quads drawn, %ld hidden, tags %ld -> %ld; %ld orbs reached, rays %ld -> %ld, %ld handed back, %ld differ\n", bad ? "FAIL" : "OK", N, quads, hidden, tags[0], tags[1], reached, rays[0], rays[1], handed, bad);
    return bad != 0;
}
static ucontext_t uc0, uc1; static int gc, rc; static char **gv;
static void entry(void) { rc = run(gc, gv); }
int main(int argc, char **argv) {   /* the native's locals need 32-bit addresses */
    void *st = mmap(0, 1 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0); gc = argc; gv = argv;
    getcontext(&uc1); uc1.uc_stack.ss_sp = st; uc1.uc_stack.ss_size = 1 << 20; uc1.uc_link = &uc0; makecontext(&uc1, entry, 0); swapcontext(&uc0, &uc1); return rc;
}
