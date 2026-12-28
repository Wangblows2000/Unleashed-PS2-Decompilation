/* Host part of tests/asm_c/test_meshcull.sh: src/platform/dc_meshcull.c against the translated originals (bin2asm +
 * mips2c of SLUS_218.46, game argmask rows) and against an independent double-precision frustum.
 * PS2 window 0x00700000-0x01100000 mapped at its own address; linked with the game's --wrap list for this file.
 *
 * A. cull math. Random cameras (fovy 10..170 deg, aspect 0.5..2.5, clip rectangle = screen, inset or wider than the
 *    screen), the planes set by the original func_00529070 -> func_00528C40. Random matrices (rotation x uniform /
 *    non-uniform scale / shear) and spheres aimed at the near plane, the far plane, the four screen edges and inside.
 *    1. conservative, exact: a culled sphere's image (an ellipsoid) lies wholly outside one frustum half-space, with
 *       the half-spaces built here in double from fovy / aspect / rectangle (support function of the ellipsoid).
 *    2. never beyond the game: for rotation x uniform scale, culled => the original func_00516560 (-> 0x516C70,
 *       0x5160C0) says 0x10.
 *    3. not vacuous: for those matrices, a sphere outside by more than the margin is culled.
 *    4. not culled: orthographic, non-standard projection, radius 0 / negative / NaN / Inf, rectangle not containing
 *       the centre; a camera word changed behind the cache is seen.
 * B. loops. The translated func_00523640 / 0x5327C0 / 0x532C40 / 0x52C660 with the real per-mesh reset (0x523900 / 0x52BEB0)
 *    and recording stubs for the callees. Run W = wrapped loop; run R = the ORIGINAL loop with node status bit 0 set
 *    for exactly the mesh sets the cull takes (one node per mesh set). Compared: call logs, the globals pages, v0.
 *    So a culled mesh set is the game's hidden-node path, and nothing else differs. Covered: node status list or
 *    none, status bit 0 already set, primitive-list vertex lists (not culled), repeat passes (D_0089C8AC), a foreign
 *    reset call inside the loop (other object: not culled, counted as mismatch), calls outside any loop.
 * E. skinned cull math (dc_meshcull_skin_test). 1 to 6 bone matrices, the sphere's images aimed: all outside one plane,
 *    all but one (that one inside, or cutting the plane), each outside a plane of its own, anywhere. Culled => ONE
 *    half-space (double) has every bone's image wholly outside, and blended points (A p (1 - w) + B p w, p in the
 *    sphere, w in [0, 1]) are outside the frustum; outside one plane by the margin under every bone => culled.
 *    Not culled: bone count 0 / 29, palette index outside the palette, a NaN / Inf bone matrix.
 * F. skinned loops. The translated func_005233A0 / func_0052C2E0 with the real resets and the real leaves
 *    func_00522F20 / func_0052CD10 (0x522DF0) over recording stubs (bone upload, program select, MSCAL, packet REF).
 *    Run W = wrapped loop; run R = the ORIGINAL loop with the leaf call suppressed (a --wrap of the leaves in this
 *    harness only) for exactly the material-setup calls the cull
 *    takes. Which those are is decided here, in the material stub, from the live loop state: result non-zero, no
 *    repeat pass, render state 0, no 0x2000, D_0089C924 & 0xFE == 0, vertex flags 0x11 / 0x31, no primitive list,
 *    own object, dc_meshcull_skin_test > 0. Compared: call logs, the globals pages (with the program key cache
 *    D_0089C954), v0. So a culled skinned mesh set is the iteration without its leaf, and nothing else differs. */
#include <stdint.h>
extern "C" { uint32_t dc_hid_cur[2]; }   /* dc_hidden.c: nothing hidden here */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define FA u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define D_PROJ 0x0089C6E0u
#define D_ORTHO 0x00873CD0u
#define D_CX 0x0089C748u
#define D_CY 0x0089C74Cu
#define D_FAR 0x0089C790u
#define D_NEAR 0x0089C794u
#define D_NODE 0x0089C880u
#define D_MSIDX 0x0089C884u
#define D_SUBIDX 0x0089C888u
#define D_OBJ 0x0089C894u
#define D_REPEAT 0x0089C8ACu
#define HEAP 0x00900000u
#define OBJ   (HEAP + 0x0000u)
#define SUBS  (HEAP + 0x0100u)   /* 4 x 0x14 */
#define MSETS (HEAP + 0x0200u)   /* 16 x 0x24 */
#define VTXL  (HEAP + 0x0600u)   /* 16 x 8 */
#define VTXD  (HEAP + 0x0700u)   /* 16 x 0x20 */
#define MATL  (HEAP + 0x0900u)
#define PRIML (HEAP + 0x0A00u)
#define NSTAT (HEAP + 0x0B00u)
#define PAL   (HEAP + 0x1000u)   /* 16 x 0x40 */
#define MS1   (HEAP + 0x2000u)   /* part A: one mesh set, one matrix */
#define MX1   (HEAP + 0x2040u)
#define RECT  (HEAP + 0x2080u)
#define OBJ2  (HEAP + 0x3000u)
struct dc_meshcull_stats { u32 tested, cull_near, cull_far, cull_side, nocam, nomatch, objskip, objdraw; };
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
void *mips_resolve(u32 a) { printf("indirect call %08x\n", a); abort(); }
static u32 env_fn(u32 a0, u32 a1);
void *mips_resolve_w(u32 a, u32, u32, u32) { if (a != 0x00123450u && a != 0x0051E560u) { printf("indirect call %08x\n", a); abort(); } return (void *)env_fn; }
u32 func_00523640(FA); u32 __real_func_00523640(FA);
u32 func_005327C0(FA); u32 __real_func_005327C0(FA);
u32 func_00532C40(FA); u32 __real_func_00532C40(FA);
u32 func_0052C660(FA); u32 __real_func_0052C660(FA);
u32 func_00533680(FA); u32 __real_func_00533680(FA);
u32 func_00533220(u32);
u32 func_005233A0(FA); u32 __real_func_005233A0(FA);
u32 func_0052C2E0(FA); u32 __real_func_0052C2E0(FA);
u32 __real_func_00522F20(u32, u32); u32 __real_func_0052CD10(u32, u32);
u32 __wrap_func_00522D50(FA); u32 __wrap_func_00522D90(FA);   /* the stubs are defined here: --wrap does not reach calls from this file */
int dc_meshcull_skin_test(u32 ms, u32 pal, u32 mtxpal, u32 nmtx, u32 npal);
struct dc_meshcull_skin_stats { u32 seen, tested, cull_near, cull_far, cull_side, state, fmt, nocam, nomatch, repeat; };
extern struct dc_meshcull_skin_stats dc_meshcull_skin;
u32 func_00532A40(FA); u32 __real_func_00532A40(FA);
u32 func_00532F30(FA); u32 __real_func_00532F30(FA);
u32 func_005239A0(FA); u32 __real_func_005239A0(FA);
u32 func_0052CA90(FA); u32 __real_func_0052CA90(FA);
u32 func_00523900(u32, u32);
u32 func_0052BEB0(u32, u32);
u32 func_00516560(u32, u32, f32);
u32 func_00529070(u32);
int dc_meshcull_test(u32 ms, u32 m);
int dc_meshcull_box(u32 ms, u32 m, u32 w);
extern struct dc_meshcull_stats dc_meshcull_st;
void dc_meshcull_report(void);
f32 func_0067B078(f32 x) { return sqrtf(fabsf(x)); }   /* EE sqrtf */
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static double urand(void) { return (rnd() & 0xFFFFFF) / 16777216.0; }
static double range(double a, double b) { return a + (b - a) * urand(); }
static double lrange(double a, double b) { return exp(range(log(a), log(b))); }
static long fails;
#define FAIL(...) do { if (fails++ < 12) { printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

/* ---------------------------------------------------------------- A: math */
struct Cam { double fovy, aspect, zn, zf, cx, cy, x0, x1, y0, y1; };   /* rectangle - centre */
static void cam_set(const Cam &c, double pn, double pf) {
    const double t = 1.0 / tan(c.fovy * 0.5);
    for (u32 k = 0; k < 0x40; k += 4) M32(D_PROJ + k) = 0;
    MF(D_PROJ) = (f32)(t / c.aspect); MF(D_PROJ + 0x14) = (f32)t;
    MF(D_PROJ + 0x28) = (f32)(-pn / (pf - pn)); MF(D_PROJ + 0x38) = (f32)(-(pf * pn) / (pf - pn));
    M32(D_PROJ + 0x2C) = 0xBF800000u;
    M32(D_ORTHO) = 0;
    for (u32 k = 0; k < 16; k++) MF(0x00768BF0u + 4 * k) = (f32)(k % 5 ? 0.125 * k : 1.0);   /* camera matrix of the light product: zero would make every light matrix equal */
    MF(D_CX) = (f32)c.cx; MF(D_CY) = (f32)c.cy;
    MF(RECT) = (f32)(c.cx + c.x0); MF(RECT + 4) = (f32)(c.cy + c.y0);
    MF(RECT + 8) = (f32)(c.cx + c.x1); MF(RECT + 12) = (f32)(c.cy + c.y1);
    h_sp = 0; func_00529070(RECT);   /* the original: rectangle offsets + func_00528C40 */
    MF(D_NEAR) = (f32)c.zn; MF(D_FAR) = (f32)c.zf;
}
static Cam cam_rand(void) {
    Cam c;
    c.fovy = range(10.0, 170.0) * M_PI / 180.0; c.aspect = range(0.5, 2.5);
    c.zn = lrange(0.05, 5.0); c.zf = c.zn * lrange(10.0, 1.0e5);
    if (rnd() % 2) { c.cx = 320; c.cy = 224; } else { c.cx = 256; c.cy = 256; }
    switch (rnd() % 4) {
    case 0: c.x0 = -c.cx; c.x1 = c.cx; c.y0 = -c.cy; c.y1 = c.cy; break;                       /* the screen */
    case 1: c.x0 = -c.cx * 1.25; c.x1 = c.cx * 1.25; c.y0 = -c.cy * 1.25; c.y1 = c.cy * 1.25; break;   /* wider */
    default: c.x0 = -c.cx * urand(); c.x1 = c.cx * urand(); c.y0 = -c.cy * urand(); c.y1 = c.cy * urand(); break;
    }
    return c;
}
/* the planes as the game's words give them (the f32 values the draw uses), in double: outward normal n, offset d:
 * outside where n.p + d > 0 */
struct Pl { double n[3], d; };
static void planes(const Cam &c, Pl *p) {
    const double p00 = MF(D_PROJ), p11 = MF(D_PROJ + 0x14);
    const double cx = MF(D_CX), cy = MF(D_CY);
    const double x0 = (double)MF(RECT) - cx, y0 = (double)MF(RECT + 4) - cy, x1 = (double)MF(RECT + 8) - cx, y1 = (double)MF(RECT + 12) - cy;
    const double tr = (x1 / cx) / p00, tl = (-x0 / cx) / p00, tt = (-y0 / cy) / p11, tb = (y1 / cy) / p11;
    const double zn = c.zn, zf = c.zf;
    /* visible: x <= tr * (-z), -x <= tl * (-z), y <= tt * (-z) (screen y points down), -y <= tb * (-z) */
    Pl q[6] = { { { 1, 0, tr }, 0 }, { { -1, 0, tl }, 0 }, { { 0, 1, tt }, 0 }, { { 0, -1, tb }, 0 },
                { { 0, 0, 1 }, zn }, { { 0, 0, -1 }, -zf } };
    for (int i = 0; i < 6; i++) {
        const double l = sqrt(q[i].n[0] * q[i].n[0] + q[i].n[1] * q[i].n[1] + q[i].n[2] * q[i].n[2]);
        for (int k = 0; k < 3; k++) q[i].n[k] /= l;
        q[i].d /= l; p[i] = q[i];
    }
}
static void mat_rand(double m[16], int kind) {   /* column major, like the game's */
    double q[4]; double l = 0;
    for (int i = 0; i < 4; i++) { q[i] = range(-1, 1); l += q[i] * q[i]; }
    l = sqrt(l) + 1e-9; for (int i = 0; i < 4; i++) q[i] /= l;
    const double x = q[0], y = q[1], z = q[2], w = q[3];
    double r[9] = { 1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w),
                    2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w),
                    2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y) };
    double s[3]; s[0] = s[1] = s[2] = lrange(0.05, 20.0);
    if (kind >= 1) { s[1] = s[0] * lrange(0.2, 5.0); s[2] = s[0] * lrange(0.2, 5.0); }
    for (int c = 0; c < 3; c++) for (int k = 0; k < 3; k++) m[4 * c + k] = r[3 * c + k] * s[c];
    if (kind == 2) for (int k = 0; k < 3; k++) m[4 + k] += m[k] * range(-1.5, 1.5), m[8 + k] += m[4 + k] * range(-1.5, 1.5);
    m[3] = m[7] = m[11] = 0; m[15] = 1; m[12] = m[13] = m[14] = 0;
}
static long a_cases, a_culled[4], a_orig10, a_tight, a_box, a_boxtight, a_boxmore;
static u64 bs = 0xD1B54A32D192ED03ull;   /* its own random numbers: the other parts keep their cases */
static u32 brnd(void) { bs ^= bs << 13; bs ^= bs >> 7; bs ^= bs << 17; return (u32)(bs >> 16); }
static u32 box_rand(double *h) {   /* a random box in the sphere, its half sizes in radii -> the vertex list's word */
    u32 w = 1u << 30;
    for (int k = 0; k < 3; k++) { h[k] = (brnd() & 0xFFFFFF) / 16777216.0 * (brnd() % 3 ? 1.0 : 0.02); w |= (u32)ceil(h[k] * 1000 + 0.01) << 10 * k; }
    return w;
}
static void math_tests(void) {
    for (long it = 0; it < 400000; it++) {
        static Cam c; static Pl pl[6];
        if (it % 16 == 0) {
            c = cam_rand();
            double pn = c.zn, pf = c.zf;
            cam_set(c, pn, pf);
            planes(c, pl);
        }
        const int kind = rnd() % 3;
        double m[16]; mat_rand(m, kind);
        const double rad = lrange(0.01, 500.0);
        double lc[3] = { range(-300, 300), range(-300, 300), range(-300, 300) };
        /* the view-space point the centre goes to: near one of the planes, or anywhere */
        double d = lrange(c.zn * 0.2, c.zf * 1.5);
        const double tx = tan(c.fovy / 2) * c.aspect, ty = tan(c.fovy / 2);
        double vx = range(-1.6, 1.6) * tx * d, vy = range(-1.6, 1.6) * ty * d;
        const int aim = rnd() % 8;
        double sm = 0;   /* a stretch scale of m for aiming */
        for (int k = 0; k < 12; k++) sm += m[k] * m[k];
        sm = sqrt(sm / 3.0);
        const double off = rad * sm * range(-1.6, 1.6);
        if (aim == 0) d = c.zn - off;
        else if (aim == 1) d = c.zf + off;
        else if (aim == 2) vx = (c.x1 / c.cx) * tx * d + off;
        else if (aim == 3) vx = (c.x0 / c.cx) * tx * d + off;
        else if (aim == 4) vy = -(c.y0 / c.cy) * ty * d + off;
        else if (aim == 5) vy = -(c.y1 / c.cy) * ty * d + off;
        const double v[3] = { vx, vy, -d };
        for (int k = 0; k < 3; k++) m[12 + k] = v[k] - (m[k] * lc[0] + m[4 + k] * lc[1] + m[8 + k] * lc[2]);
        for (int k = 0; k < 16; k++) MF(MX1 + 4 * k) = (f32)m[k];
        MF(MS1) = (f32)lc[0]; MF(MS1 + 4) = (f32)lc[1]; MF(MS1 + 8) = (f32)lc[2]; MF(MS1 + 12) = (f32)rad;
        const int r = dc_meshcull_test(MS1, MX1);
        a_cases++; a_culled[r < 0 ? 0 : r]++;
        if (r < 0) { FAIL("no camera for a standard projection (it %ld)", it); continue; }
        /* exact: the f32 values the game holds, in double */
        double fm[16], fc[3]; for (int k = 0; k < 16; k++) fm[k] = MF(MX1 + 4 * k);
        for (int k = 0; k < 3; k++) fc[k] = MF(MS1 + 4 * k);
        const double fr = MF(MS1 + 12);
        double cv[3]; for (int k = 0; k < 3; k++) cv[k] = fm[12 + k] + fm[k] * fc[0] + fm[4 + k] * fc[1] + fm[8 + k] * fc[2];
        double best = -1e300, bestrel = -1e300;
        for (int i = 0; i < 6; i++) {
            const double *n = pl[i].n;
            double an[3]; for (int k = 0; k < 3; k++) an[k] = fm[4 * k] * n[0] + fm[4 * k + 1] * n[1] + fm[4 * k + 2] * n[2];
            const double ext = fr * sqrt(an[0] * an[0] + an[1] * an[1] + an[2] * an[2]);
            const double val = n[0] * cv[0] + n[1] * cv[1] + n[2] * cv[2] + pl[i].d - ext;
            if (val > best) best = val;
            const double mar = val - (0.03 * ext + 3e-4 * (fabs(cv[0]) + fabs(cv[1]) + fabs(cv[2])));
            if (mar > bestrel) bestrel = mar;
        }
        if (r > 0 && !(best > 0.0))
            FAIL("culled (%d) a sphere that reaches into the frustum: it %ld kind %d aim %d best %g rad %g", r, it, kind, aim, best, fr);
        {   /* the box: culled only with all eight corners outside one plane; kept only when no plane but the far one has them outside by the margin */
            double h[3], bb = -1e300, bm = -1e300; const u32 w = box_rand(h);
            const int b = dc_meshcull_box(MS1, MX1, w);
            for (int i = 0; i < 6; i++) {
                double lo = 1e300, ext = 0;
                for (int q = 0; q < 8; q++) {
                    double v = pl[i].d;
                    for (int k = 0; k < 3; k++) { double t = cv[k]; for (int j = 0; j < 3; j++) t += fm[4 * j + k] * h[j] * fr * (q >> j & 1 ? 1 : -1); v += pl[i].n[k] * t; }
                    if (v < lo) lo = v;
                }
                for (int j = 0; j < 3; j++) { double t = 0; for (int k = 0; k < 3; k++) t += fm[4 * j + k] * pl[i].n[k]; ext += fabs(t) * fr * (h[j] * 0.01 + 0.003); }
                if (i != 5 && lo > bb) bb = lo;
                const double mar = lo - ext - 1e-3 * (fabs(cv[0]) + fabs(cv[1]) + fabs(cv[2]));
                if (i != 5 && mar > bm) bm = mar;
            }
            a_box += b > 0; a_boxmore += b > 0 && !r;
            if (b > 0 && !(bb > 0.0)) FAIL("culled (%d) a box that reaches into the frustum: it %ld kind %d aim %d best %g rad %g", b, it, kind, aim, bb, fr);
            if (bm > 0.0) { a_boxtight++; if (!b) FAIL("kept a box outside by the margin: it %ld kind %d aim %d margin %g rad %g", it, kind, aim, bm, fr); }
            if (dc_meshcull_box(MS1, MX1, w & 0x3FFFFFFFu) || dc_meshcull_box(MS1, MX1, 0)) FAIL("a word without a box culled");
        }
        if (kind == 0) {
            h_sp = 0; const u32 o = func_00516560(MS1, MX1, (f32)fr);
            a_orig10 += o == 0x10;
            if (r > 0 && o != 0x10) FAIL("culled (%d) where the original returns %x: it %ld aim %d", r, o, it, aim);
            if (bestrel > 0.0) { a_tight++; if (r == 0) FAIL("kept a sphere outside by the margin: it %ld aim %d best %g rad %g", it, aim, best, fr); }
        }
    }
    /* not culled */
    Cam c = cam_rand(); c.x0 = -c.cx; c.x1 = c.cx; c.y0 = -c.cy; c.y1 = c.cy; c.zn = 1; c.zf = 1000; c.fovy = 1.0; c.aspect = 1.3;
    cam_set(c, c.zn, c.zf);
    for (int k = 0; k < 16; k++) MF(MX1 + 4 * k) = k % 5 == 0 ? 1.0f : 0.0f;
    MF(MS1) = 0; MF(MS1 + 4) = 0; MF(MS1 + 8) = 500.0f; MF(MS1 + 12) = 10.0f;   /* far behind the camera */
    if (dc_meshcull_test(MS1, MX1) != 1) FAIL("reference sphere behind the camera not culled");
    M32(D_ORTHO) = 1; if (dc_meshcull_test(MS1, MX1) > 0) FAIL("culled under an orthographic projection"); M32(D_ORTHO) = 0;
    static const u32 offs[] = { 4, 8, 0xC, 0x10, 0x18, 0x1C, 0x20, 0x24, 0x30, 0x34, 0x3C };
    for (unsigned i = 0; i < sizeof offs / sizeof offs[0]; i++) {
        MF(D_PROJ + offs[i]) = 0.25f; if (dc_meshcull_test(MS1, MX1) > 0) FAIL("culled with projection word +%x set", offs[i]);
        MF(D_PROJ + offs[i]) = 0.0f;
    }
    MF(D_PROJ + 0x2C) = 1.0f; if (dc_meshcull_test(MS1, MX1) > 0) FAIL("culled with w = +z"); MF(D_PROJ + 0x2C) = -1.0f;
    if (dc_meshcull_test(MS1, MX1) != 1) FAIL("camera cache did not recover");
    static const u32 badr[] = { 0, 0x80000000u, 0xC1200000u, 0x7F800000u, 0x7FC00000u, 0xFF800000u };
    for (unsigned i = 0; i < 6; i++) { M32(MS1 + 12) = badr[i]; if (dc_meshcull_test(MS1, MX1) > 0) FAIL("culled with radius %08x", badr[i]); }
    MF(MS1 + 12) = 10.0f;
    MF(0x0089C79Cu) = 5.0f; if (dc_meshcull_test(MS1, MX1) > 0) FAIL("culled with the rectangle beside the centre");
    MF(0x0089C79Cu) = -(f32)c.cx;
    M32(D_PROJ) = 0x7FC00000u; if (dc_meshcull_test(MS1, MX1) > 0) FAIL("culled with a NaN projection");
    cam_set(c, c.zn, c.zf);
    MF(D_NEAR) = 600.0f; MF(D_FAR) = 700.0f;   /* cull range narrower than the projection's: the wider one counts */
    MF(MS1 + 8) = -100.0f; if (dc_meshcull_test(MS1, MX1) != 0) FAIL("culled inside the projection's range (cull near beyond it)");
    MF(D_NEAR) = 1.0f; MF(D_FAR) = 50.0f;
    if (dc_meshcull_test(MS1, MX1) != 0) FAIL("culled inside the projection's range (cull far before it)");
    cam_set(c, 0.5, 100.0);                     /* projection narrower than the cull range: the cull range counts */
    MF(MS1 + 8) = -500.0f; if (dc_meshcull_test(MS1, MX1) != 0) FAIL("culled inside the cull range");
    MF(MS1 + 8) = -1200.0f; if (dc_meshcull_test(MS1, MX1) != 2) FAIL("far cull missing");
    printf("meshcull math: %ld cases: kept %ld, near %ld, far %ld, side %ld; original 0x10 on %ld uniform cases, "
           "%ld outside by the margin\n", a_cases, a_culled[0], a_culled[1], a_culled[2], a_culled[3], a_orig10, a_tight);
    printf("meshcull boxes: %ld culled, %ld of them not by the sphere, %ld outside by the margin\n", a_box, a_boxmore, a_boxtight);
    if (a_boxmore < 5000 || a_boxtight < 5000) FAIL("box coverage too thin");
    if (a_culled[1] < 1000 || a_culled[2] < 1000 || a_culled[3] < 1000 || a_culled[0] < 1000 || a_tight < 1000)
        FAIL("math coverage too thin");
}

/* ---------------------------------------------------------------- B: loops */
#define LOGN 512
static u32 lg[2][LOGN][6], nlg[2], pass_, lost;
static u32 seed_case, rep_done[16], foreign_ret;
static long b_box, c_box;
static void logc(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0) {
    if (nlg[pass_] >= LOGN) { lost++; return; }
    u32 *L = lg[pass_][nlg[pass_]++];
    L[0] = id; L[1] = M32(D_MSIDX); L[2] = a; L[3] = b; L[4] = c; L[5] = d;
}
static u32 hsh(u32 id) { u32 h = (seed_case * 2654435761u) ^ (M32(D_MSIDX) * 40503u) ^ (id * 0x9E3779B1u); h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12; return h; }
static u32 mh(u32 a) { u32 h = 2166136261u; for (u32 k = 0; k < 0x40; k += 4) h = (h ^ M32(a + k)) * 16777619u; return h; }
extern "C" {
u32 func_005184C0(u32 d, u32 a, u32 b) {   /* Matrix4_Multiply: d = a x b */
    f32 t[16];
    for (int c = 0; c < 4; c++) for (int r = 0; r < 4; r++) {
        f32 s = 0; for (int k = 0; k < 4; k++) s += MF(a + 4 * (4 * k + r)) * MF(b + 4 * (4 * c + k));
        t[4 * c + r] = s;
    }
    for (int k = 0; k < 16; k++) MF(d + 4 * k) = t[k];
    return d;
}
/* F: the material-setup calls of a skinned loop, numbered; hide[] = the calls whose mesh set the cull must take */
#define MPL (HEAP + 0x0C00u)   /* 16 x 8 palette indices */
static u32 skin_mode, mseq, hide[256], nhide, f_elig, f_state[32];   /* f_state: sets culled, by render state */
static u32 rot_light, not_next; static long d_next;   /* rot_light: the light matrix counts by its rotation (what 0x523300 reads); not_next: anything but the matrix product was sent since the last draw */
static u32 mrot(u32 a) { u32 h = 2166136261u; for (u32 k = 0; k < 11; k++) if (k % 4 != 3) h = (h ^ M32(a + 4 * k)) * 16777619u; return h; }
static u32 vu_mvp, vu_light;   /* what the matrices in VU memory were made from: compared at every draw, not at the uploads */
static u32 vu_env[4], env_quiet; static long d_env;   /* what the environment matrices in VU memory were made from, by kind; env_quiet: compared at the draws, not at the calls */
static u32 material(u32 id) {   /* 0x522D50 / 0x522D90: material setup; picks the environment branch */
    const u32 h = hsh(id);
    static const u32 env[8] = { 0, 2, 8, 0, 3, 0x10, 1, 0x12 };
    M32(0x0089C938u) = (M32(0x0089C938u) & ~0x1Fu) | (env_quiet && (h >> 20 & 1) ? 0x10u : env[h & 3 ? h & 3 : (h >> 16) & 7]);   /* (instances: half of them the rings' kind) */
    if (h >> 4 & 1) { M32(0x0089C698u) = 1; vu_light = h; }   /* -0x3968: light matrix reload: its place holds something else now */
    logc(id, M32(0x0089C870u), M32(0x0089C878u), M32(0x0089C88Cu), M32(0x0089C890u));
    const u32 v = (h >> 8) % 6 != 0;
    if (skin_mode) {
        const u32 i = M32(D_MSIDX);
        if ((h >> 12) % 7 == 0 && i < 16 && !rep_done[i]) { rep_done[i] = 1; M32(D_REPEAT) = 1; } else M32(D_REPEAT) = 0;
        if (mseq < 255) mseq++;
        if (pass_ == 0) {
            u32 e = v && !M32(D_REPEAT) && M32(D_OBJ) == OBJ && i < 16;
            const u32 ms = MSETS + 0x24 * i, ve = VTXL + 8 * i, vd = VTXD + 0x20 * i;
            const u32 rs = M32(0x0089C934u) | M32(0x0089C938u);
            e = e && (rs == 0 || rs == 1 || rs == 3 || (rs == 0x10 && M32(vd) == 0x31)) && !(M32(0x0089C900u) && M32(0x0089C940u));
            e = e && !(skin_mode == 5 && (M32(0x0089C924u) & 0xFEu));
            e = e && !(M32(ve) & 0x00FF0000u) && (M32(vd) == 0x11 || M32(vd) == 0x31);
            f_elig += e;
            hide[mseq] = e && dc_meshcull_skin_test(ms, PAL, MPL + 0x20 * i, M32(vd + 0xC), M32(OBJ + 0x34)) > 0;
            nhide += hide[mseq]; f_state[rs & 31] += hide[mseq];
        }
    }
    return v;
}
u32 func_00522D50(FA) { not_next = 1; return material(1); }
static u32 cb_ortho;   /* a material callback that sets another camera */
u32 func_00522D90(u32 a0) { if (cb_ortho) M32(0x00873CD0u) = 1; return material(2) + 0 * a0; }
u32 func_005246B0(u32 a0) { not_next = 1; if (M32(0x00873D08u)) { printf("material callback bypassed\n"); abort(); } return material(1) + 0 * a0; }
u32 func_0052AF30(u32 a0) { if (M32(0x00873D08u)) { printf("material callback bypassed\n"); abort(); } return material(2) + 0 * a0; }
static u32 menv(u32 a) { u32 h = 2166136261u; for (u32 k = 0; k < 11; k++) if (k % 4 < 2) h = (h ^ M32(a + 4 * k)) * 16777619u; return h; }   /* what 0x51E560 reads */
static u32 env_fn(u32 a0, u32 a1) {
    not_next = 1;
    vu_env[a1 & 3] = M32(0x00872884u) == 0x0051E560u ? menv(a0) : mh(a0) * 7;
    if (!env_quiet) logc(28, mh(a0), a1);
    return 0;
}
u32 func_00523300(u32 a0) { not_next = 1; vu_light = (rot_light ? mrot(a0) : mh(a0)) * 3; M32(0x0089C698u) = 0; if (skin_mode) logc(3, mh(a0)); return 0; }
u32 func_0052BAA0(u32 a0) { vu_light = mh(a0) * 5; M32(0x0089C698u) = 0; if (skin_mode) logc(4, mh(a0)); return 0; }
u32 func_00536A60(u32 a0, u32 a1) { if (a0 == 1) vu_mvp = mh(a1); if (skin_mode || a0 != 1) logc(5, a0, mh(a1)); return 0; }
u32 func_0051E640(u32 a0, u32 a1) { not_next = 1; vu_env[a1 & 3] = mh(a0) * 11; if (!env_quiet) logc(6, mh(a0), a1); return 0; }
u32 dc_gp_mvp(u32 a, u32 b) { static u32 t[16] __attribute__((aligned(16))); func_005184C0((u32)(uintptr_t)t, a, b); return func_00536A60(1, (u32)(uintptr_t)t); }
u32 dc_gp_reg0(u32 a0) { logc(13, a0, 0); return 0; }
static u32 next_ve; static u32 flat_lists;
static u32 draw(u32 id, u32 a0, u32 a1) {
    const u32 i = M32(D_MSIDX), h = hsh(id);
    not_next = 0;
    next_ve = id == 7 ? a0 : 0;
    logc(id, a0, a1, M32(D_NODE)); logc(30, vu_mvp, vu_light, M32(0x0089C914u)); if (env_quiet) logc(29, vu_env[2], vu_env[3], M32(0x0089C938u) & 0x1F);
    if ((h & 7) == 0 && i < 16 && !rep_done[i]) { rep_done[i] = 1; M32(D_REPEAT) = 1; }   /* draw this one again */
    else M32(D_REPEAT) = 0;
    if ((h >> 3) % 5 == 0) {   /* a foreign reset call inside the loop: another object's draw state */
        const u32 so = M32(D_OBJ);
        M32(D_OBJ) = OBJ2;
        foreign_ret |= func_00523900(0, M32(SUBS)); foreign_ret |= func_0052BEB0(0, M32(SUBS)); foreign_ret |= func_00533220(0);
        M32(D_OBJ) = so;
    }
    return 0;
}
u32 func_00523060(u32 a0) { return draw(7, a0, 0); }
u32 dc_gp_kick_next(u32 a0, u32 mark) {   /* as 0x523060, for a mesh like the one before but for its matrix */
    if (mark != 4 || not_next || a0 != next_ve) FAIL("marked as the mesh before it, but is not (mark %u, sent %u)", mark, not_next);
    d_next++; d_env += (M32(0x0089C938u) & 0x1F) != 0; return draw(7, a0, 0);
}
/* the small rings' tag: each of them as the ordinary way draws it (its test too), so that the logs are the original's */
u32 dc_nncull_flat; static long d_flat, d_flatn;
u32 __wrap_func_00533220(u32);
void dc_gp_rings(u32 ve, u32 last, u32 list, u32 n) {
    if (not_next || ve != next_ve || !n || n > dc_nncull_flat || (M32(0x0089C938u) & 0x1F) != 0x10) FAIL("flat rings behind another mesh (%u of %u)", n, dc_nncull_flat);
    d_flat++; d_flatn += n;
    for (u32 i = 0; i < n; i++) {
        const u32 m = M32(list + 4 * i);
        for (u32 q = 0; m && q < 12; q++) if (q % 4 != 3 && M32(m + 4 * q) != M32(last + 4 * q)) FAIL("a flat ring with another rotation");
        M32(0x0089C898u) = m; M32(0x0089C89Cu) = flat_lists ? flat_lists + 0x40 * ((m - PAL) / 0x40) : 0;
        if (__wrap_func_00533220(0)) continue;
        dc_gp_mvp(0x0089C6E0u, m); dc_gp_kick_next(ve, 4);
    }
}
u32 func_0052F940(u32 a0, u32 a1) { return draw(8, a0, a1); }
u32 func_0052CF60(u32 a0) { return draw(9, a0, 0); }
u32 func_0052C140(u32 a0, u32 a1, u32 a2, u32 a3) { vu_mvp = mh(a2) ^ a3; return draw(10, a0, a1 ^ mh(a2) ^ a3 * 3u); }
u32 func_0052C090(void) { logc(11); return 0; }
u32 func_00536420(u32 a0) { logc(17, a0); return 0; }
u32 func_005371C0(u32 a0, u32 a1) { logc(13, a0, a1); return 0; }
u32 func_00523B80(void) { logc(14); return 0; }
u32 func_0051E810(void) { logc(15); return 0; }
u32 func_0051E9E0(void) { logc(16); return 0; }
u32 func_0052C270(u32 a0, u32 a1) { logc(12, a0, mh(a1)); return hsh(12) % 4 ? 1 : (u32)-1; }
/* under the skinned leaves */
static u32 foreign_mat;
u32 func_00522E50(u32 a0, u32 a1, u32 a2) { u32 h = a2; for (u32 i = 0; i < a2 && i < 8; i++) h = h * 31u + M32(a1 + 4 * i); logc(21, a0, h, a2); return 0; }
u32 func_00536110(u32 a0) { logc(22, a0); return 0; }
u32 func_005371F0(void) { logc(23); return 0; }
u32 func_00537220(u32 a0, u32 a1, u32 a2) {
    logc(20, a0, a1, a2);
    if (hsh(20) % 5 == 0) {   /* a foreign material setup inside the loop: another object's draw */
        const u32 so = M32(D_OBJ), want = (hsh(1) >> 8) % 6 != 0, want2 = (hsh(2) >> 8) % 6 != 0;
        M32(D_OBJ) = OBJ2;
        foreign_mat += __wrap_func_00522D50(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) != want;
        foreign_mat += __wrap_func_00522D90(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) != want2;
        M32(D_OBJ) = so;
    }
    return 0;
}
u32 func_00529DB0(u32 a0) { logc(24, a0); return 0; }
u32 func_00529C50(f32 a, f32 b, f32 c, f32 d) { logc(25, (u32)(a * 4 + b * 2 + c), (u32)d); return 0; }
u32 func_00529FC0(u32 a0) { logc(26, a0); return 0; }
u32 func_0052F570(u32 a0, u32 a1, u32 a2) { logc(27, a0, a1, mh(a2)); return 0; }
/* the leaves: R runs the original loop without the leaf of the culled mesh sets */
u32 __wrap_func_00522F20(u32 a0, u32 a1) { if (pass_ == 1 && skin_mode && hide[mseq]) return 0; return __real_func_00522F20(a0, a1); }
u32 __wrap_func_0052CD10(u32 a0, u32 a1) { if (pass_ == 1 && skin_mode && hide[mseq]) return 0; return __real_func_0052CD10(a0, a1); }
}
static const u32 cmp_rng[][2] = { { 0x00873000u, 0x1000 }, { 0x0089C000u, 0x1000 }, { HEAP, 0xB00 }, { PAL, 0x400 } };
#define NCR 4
static u8 snap0[NCR][0x1000], snapw[NCR][0x1000];
static void snap(u8 (*s)[0x1000]) { for (u32 i = 0; i < NCR; i++) memcpy(s[i], (void *)(uintptr_t)cmp_rng[i][0], cmp_rng[i][1]); }
static void put(u8 (*s)[0x1000]) { for (u32 i = 0; i < NCR; i++) memcpy((void *)(uintptr_t)cmp_rng[i][0], s[i], cmp_rng[i][1]); }
static long b_cases, b_sets, b_culled, b_hidden, b_prim, b_repeat, b_foreign;
static void loop_tests(void) {
    typedef u32 (*LF)(FA);
    static const LF wrapf[4] = { func_00523640, func_005327C0, func_00532C40, func_0052C660 },
                    realf[4] = { __real_func_00523640, __real_func_005327C0, __real_func_00532C40, __real_func_0052C660 };
    for (u32 it = 0; it < 60000; it++) {
        const u32 which = it % 4, palette = which == 0 || which == 3;
        seed_case = it;
        /* camera */
        Cam c = cam_rand(); c.zn = 1.0; c.zf = lrange(200.0, 5000.0);
        cam_set(c, c.zn, c.zf);
        /* state words the loops and the reset read */
        for (u32 a = 0x0089C8B0u; a < 0x0089C900u; a += 4) M32(a) = rnd() % 4 == 0;
        M32(0x0089C8E4u) = rnd() % 3 ? 0 : 2;          /* -0x371C: 0x532C40's 0x52C090 / 0x52C140 branch */
        M32(0x0089C8C4u) = rnd() % 3 == 0;             /* -0x373C: 0x532C40's own mesh-set cull (flag 0x10) */
        M32(0x0089C870u) = M32(0x0089C878u) = 0xFFFFFFFFu;
        M32(D_REPEAT) = 0;
        const u32 nset = 1 + rnd() % 12, sub = SUBS + 0x14 * (rnd() % 4), subidx = (sub - SUBS) / 0x14;
        for (u32 a = OBJ; a < OBJ + 0x40; a += 4) M32(a) = 0;
        M32(OBJ + 0x14) = MATL; M32(OBJ + 0x18) = 16; M32(OBJ + 0x1C) = VTXL; M32(OBJ + 0x24) = PRIML;
        M32(OBJ + 0x38) = 4; M32(OBJ + 0x3C) = SUBS;
        M32(sub) = (rnd() & 0x1FF) | (rnd() % 2 ? 0x100 : 0); M32(sub + 4) = nset; M32(sub + 8) = MSETS;
        M32(D_OBJ) = OBJ; M32(D_SUBIDX) = subidx;
        /* outside its draw (another object's, another sub-object's state): nothing is culled */
        const int outside = it % 64 < 8 ? 1 + (it >> 2 & 1) : 0;
        if (outside == 1) M32(D_OBJ) = OBJ2; else if (outside) M32(D_SUBIDX) = subidx ^ 1;
        b_foreign += outside != 0;
        M32(0x00873D08u) = rnd() % 4 == 0 ? 0x00123460u : 0;   /* material callback */
        M32(0x00873E88u) = rnd() % 2; *(volatile u8 *)(uintptr_t)0x00873E87u = rnd() % 2 ? 0x80 : 1;
        M32(0x00872884u) = 0x00123450u;
        const int use_list = rnd() % 4 != 0;
        u32 st[16], vfl[16]; int pred[16];
        /* one view matrix x world for the single-matrix loops; a palette for 0x523640 */
        double m[16];
        for (u32 i = 0; i < 16; i++) {
            mat_rand(m, rnd() % 3 == 0);
            m[12] = range(-50, 50); m[13] = range(-50, 50); m[14] = range(-100, 20);
            for (int k = 0; k < 16; k++) MF(PAL + 0x40 * i + 4 * k) = (f32)m[k];
        }
        const u32 mtx1 = PAL + 0x40 * (rnd() % 16);
        for (u32 i = 0; i < nset; i++) {
            const u32 ms = MSETS + 0x24 * i, mi = i && rnd() & 1 ? M32(ms - 0x24 + 0x14) : rnd() % 16, vi = i;
            const u32 mx = palette ? PAL + 0x40 * mi : mtx1;
            /* centre: a view-space point around the frustum, pulled back through the matrix (affine inverse by solve) */
            double fm[16]; for (int k = 0; k < 16; k++) fm[k] = MF(mx + 4 * k);
            const double d = lrange(0.3, c.zf * 1.6) * (rnd() % 5 == 0 ? -1.0 : 1.0);
            const double v[3] = { range(-2, 2) * tan(c.fovy / 2) * c.aspect * fabs(d) - fm[12], range(-2, 2) * tan(c.fovy / 2) * fabs(d) - fm[13], -d - fm[14] };
            const double det = fm[0] * (fm[5] * fm[10] - fm[9] * fm[6]) - fm[4] * (fm[1] * fm[10] - fm[9] * fm[2]) + fm[8] * (fm[1] * fm[6] - fm[5] * fm[2]);
            double lc[3] = { 0, 0, 0 };
            if (fabs(det) > 1e-9) {
                lc[0] = (v[0] * (fm[5] * fm[10] - fm[9] * fm[6]) - fm[4] * (v[1] * fm[10] - fm[9] * v[2]) + fm[8] * (v[1] * fm[6] - fm[5] * v[2])) / det;
                lc[1] = (fm[0] * (v[1] * fm[10] - fm[9] * v[2]) - v[0] * (fm[1] * fm[10] - fm[9] * fm[2]) + fm[8] * (fm[1] * v[2] - v[1] * fm[2])) / det;
                lc[2] = (fm[0] * (fm[5] * v[2] - v[1] * fm[6]) - fm[4] * (fm[1] * v[2] - v[1] * fm[2]) + v[0] * (fm[1] * fm[6] - fm[5] * fm[2])) / det;
            }
            MF(ms) = (f32)lc[0]; MF(ms + 4) = (f32)lc[1]; MF(ms + 8) = (f32)lc[2]; MF(ms + 12) = (f32)lrange(0.05, 40.0);
            M32(ms + 0x10) = i; M32(ms + 0x14) = mi; M32(ms + 0x18) = rnd() % 16; M32(ms + 0x1C) = vi; M32(ms + 0x20) = rnd() % 16;
            vfl[i] = rnd() % 6 == 0 ? 0x00010000u | (rnd() & 1) : rnd() & 0x01000001u;
            M32(VTXL + 8 * vi) = vfl[i]; M32(VTXL + 8 * vi + 4) = VTXD + 0x20 * vi;
            M32(VTXD + 0x20 * vi) = rnd() % 3; M32(VTXD + 0x20 * vi + 4) = 1 + rnd() % 900; M32(VTXD + 0x20 * vi + 8) = VTXD + 0x20 * vi + 0x18;
            M32(VTXD + 0x20 * vi + 0x18) = rnd() % 2 ? 0x01000103u : 0x01000404u;
            double bh[3]; const u32 bw = M32(VTXD + 0x20 * vi + 0x10) = brnd() % 3 ? box_rand(bh) : 0;
            st[i] = rnd() % 5 == 0 ? 1 | (rnd() & 0x422) : rnd() % 3 == 0 ? rnd() & 0x422 : 0;
            if (!use_list) st[i] = 0;
            rep_done[i] = 0;
            const int t = dc_meshcull_test(ms, mx);
            if (t < 0) FAIL("loop case without camera");
            const int bx = t == 0 && dc_meshcull_box(ms, mx, bw) > 0;
            pred[i] = !outside && !(st[i] & 1) && !(vfl[i] & 0x00FF0000u) && (t > 0 || bx); b_box += pred[i] && bx;
            b_sets++; b_culled += pred[i]; b_hidden += st[i] & 1; b_prim += (vfl[i] & 0x00FF0000u) != 0;
        }
        const u32 a2 = palette ? PAL : mtx1;
        snap(snap0);
        const struct dc_meshcull_stats s0 = dc_meshcull_st;
        /* W: the wrapped loop */
        for (u32 i = 0; i < nset; i++) M32(NSTAT + 4 * i) = st[i];
        pass_ = 0; nlg[0] = 0; foreign_ret = 0; h_sp = 0; vu_mvp = vu_light = 0;
        const u32 rw = wrapf[which](OBJ, sub, a2, use_list ? NSTAT : 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        const u32 fw = foreign_ret;
        const struct dc_meshcull_stats s1 = dc_meshcull_st;
        snap(snapw);
        /* R: the original loop, the culled mesh sets' nodes hidden */
        put(snap0);
        for (u32 i = 0; i < nset; i++) { M32(NSTAT + 4 * i) = st[i] | (pred[i] ? 1u : 0u); rep_done[i] = 0; }
        pass_ = 1; nlg[1] = 0; foreign_ret = 0; h_sp = 0; vu_mvp = vu_light = 0;
        const u32 rr = realf[which](OBJ, sub, a2, NSTAT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        b_cases++;
        u32 np = 0; for (u32 i = 0; i < nset; i++) np += pred[i];
        const u32 dcull = (s1.cull_near - s0.cull_near) + (s1.cull_far - s0.cull_far) + (s1.cull_side - s0.cull_side);
        if (rw != rr) FAIL("loop %u case %u: v0 %x != %x", which, it, rw, rr);
        if (fw || foreign_ret) FAIL("loop %u case %u: a foreign reset call was culled", which, it);
        if (nlg[0] != nlg[1] || memcmp(lg[0], lg[1], nlg[0] * sizeof lg[0][0])) {
            FAIL("loop %u case %u: call logs differ (%u / %u entries, %u predicted culls of %u)", which, it, nlg[0], nlg[1], np, nset);
            for (u32 k = 0; k < nlg[0] && k < nlg[1] && fails < 3; k++) if (memcmp(lg[0][k], lg[1][k], sizeof lg[0][0])) {
                printf("  first difference at %u: W id %u ms %u %x %x | R id %u ms %u %x %x\n", k, lg[0][k][0], lg[0][k][1], lg[0][k][2], lg[0][k][3], lg[1][k][0], lg[1][k][1], lg[1][k][2], lg[1][k][3]); break; }
        }
        if (dcull != np) FAIL("loop %u case %u: %u culls counted, %u predicted", which, it, dcull, np);
        for (u32 i = 0; i < NCR; i++) {
            const u8 *w = snapw[i], *r = (const u8 *)(uintptr_t)cmp_rng[i][0];
            for (u32 k = 0; k < cmp_rng[i][1]; k++) if (w[k] != r[k]) {
                FAIL("loop %u case %u: memory differs at %08x (W %02x, R %02x)", which, it, cmp_rng[i][0] + k, w[k], r[k]); break; }
        }
        for (u32 i = 0; i < 16; i++) b_repeat += rep_done[i];
    }
    /* outside any loop the resets pass through */
    M32(D_OBJ) = OBJ; M32(D_MSIDX) = 0;
    const struct dc_meshcull_stats s0 = dc_meshcull_st;
    if (func_00523900(0, M32(SUBS)) || func_0052BEB0(0, M32(SUBS)) || func_00533220(0)) FAIL("reset outside a loop returned non-zero");
    if (memcmp(&s0, &dc_meshcull_st, sizeof s0)) FAIL("reset outside a loop was tested");
    if (lost) FAIL("log overflow");
    printf("meshcull loops: %ld cases, %ld mesh sets: %ld culled, %ld hidden by status, %ld primitive-list, %ld repeat "
           "passes, %ld cases outside their draw\n", b_cases, b_sets, b_culled, b_hidden, b_prim, b_repeat, b_foreign);
    printf("meshcull loops: %ld culled by the box\n", b_box);
    if (b_box < 1000) FAIL("box coverage of the loops too thin");
    if (b_culled < 5000 || b_hidden < 5000 || b_prim < 5000 || b_repeat < 1000 || b_foreign < 1000 ||
        b_sets - b_culled - b_hidden < 5000) FAIL("loop coverage too thin");
}

/* ---------------------------------------------------------------- C: whole objects
 * The translated func_00532A40 / func_00532F30 (with the real 0x52BC00 and the loops of B). W = wrapped, R = original
 * with the culled nodes hidden. When every mesh set the walk reaches is hidden or culled (and flags & 0x1101 == 0)
 * W must submit nothing and R must reach no material setup / draw; otherwise W == R (logs, globals, v0). */
static long c_cases, c_skip, c_keep, c_flagkeep;
static void object_tests(void) {
    typedef u32 (*LF)(FA);
    static const LF wrapf[4] = { func_00532A40, func_00532F30, func_005239A0, func_0052CA90 },
                    realf[4] = { __real_func_00532A40, __real_func_00532F30, __real_func_005239A0, __real_func_0052CA90 };
    static const u32 masks[5] = { 0x80000000u, 0x305, 0x307, 0x101, 0x102 };
    static const u32 flagv[10] = { 0x60, 0x60, 0x60, 0, 2, 0x20, 0x40, 0x100, 0x1000, 1 };
    for (u32 it = 0; it < 60000; it++) {
        const u32 which = it % 4;   /* 2, 3: a palette; no skinned sub-objects then (F has their loops) */
        seed_case = it + 1000000;
        Cam c = cam_rand(); c.zn = 1.0; c.zf = lrange(200.0, 5000.0);
        cam_set(c, c.zn, c.zf);
        for (u32 a = 0x0089C8B0u; a < 0x0089C900u; a += 4) M32(a) = rnd() % 4 == 0;
        M32(0x0089C950u) = rnd() % 2; for (u32 a = 0x0089C954u; a <= 0x0089C984u; a += 4) if (a != 0x0089C958u) M32(a) = rnd() % 5;   /* left set by the last draw: 0x532A40 resets them */
        M32(0x0089C870u) = M32(0x0089C878u) = 0xFFFFFFFFu;
        M32(D_REPEAT) = 0;
        const u32 nsub = 1 + rnd() % 3, mask = masks[rnd() % 5], flags = flagv[rnd() % 10];
        for (u32 a = OBJ; a < OBJ + 0x40; a += 4) M32(a) = 0;
        M32(OBJ + 0x14) = MATL; M32(OBJ + 0x18) = 16; M32(OBJ + 0x1C) = VTXL; M32(OBJ + 0x24) = PRIML;
        M32(OBJ + 0x38) = nsub; M32(OBJ + 0x3C) = SUBS;
        double m[16]; mat_rand(m, rnd() % 3 == 0);
        m[12] = range(-50, 50); m[13] = range(-50, 50); m[14] = range(-100, 20);
        for (int k = 0; k < 16; k++) MF(PAL + 4 * k) = (f32)m[k];
        const u32 mtx1 = PAL;
        const int outside = rnd() % 5 < 3;
        u32 st[16], g = 0; int pred[16], allskip = 1;
        for (u32 sI = 0; sI < nsub; sI++) {
            const u32 sub = SUBS + 0x14 * sI, n = 1 + rnd() % 4;
            const u32 ty = (1u << (rnd() % 3)) | (which < 2 && rnd() % 4 == 0 ? 0x200u : 0x100u) | (which < 2 && rnd() % 8 == 0 ? 0x300u : 0);
            M32(sub) = ty; M32(sub + 4) = n; M32(sub + 8) = MSETS + 0x24 * g;
            const int reached = (mask == 0x80000000u || ((ty & mask & 7) && (ty & mask & 0x300))) && !(ty & 0x200);
            for (u32 k = 0; k < n; k++, g++) {
                const u32 ms = MSETS + 0x24 * g;
                double fm[16]; for (int q = 0; q < 16; q++) fm[q] = MF(mtx1 + 4 * q);
                const double d = lrange(0.3, c.zf * 1.2) * (outside || rnd() % 5 == 0 ? -1.0 : 1.0);
                const double v[3] = { range(-2, 2) * tan(c.fovy / 2) * c.aspect * fabs(d) - fm[12], range(-2, 2) * tan(c.fovy / 2) * fabs(d) - fm[13], -d - fm[14] };
                const double det = fm[0] * (fm[5] * fm[10] - fm[9] * fm[6]) - fm[4] * (fm[1] * fm[10] - fm[9] * fm[2]) + fm[8] * (fm[1] * fm[6] - fm[5] * fm[2]);
                double lc[3] = { 0, 0, 0 };
                if (fabs(det) > 1e-9) {
                    lc[0] = (v[0] * (fm[5] * fm[10] - fm[9] * fm[6]) - fm[4] * (v[1] * fm[10] - fm[9] * v[2]) + fm[8] * (v[1] * fm[6] - fm[5] * v[2])) / det;
                    lc[1] = (fm[0] * (v[1] * fm[10] - fm[9] * v[2]) - v[0] * (fm[1] * fm[10] - fm[9] * fm[2]) + fm[8] * (fm[1] * v[2] - v[1] * fm[2])) / det;
                    lc[2] = (fm[0] * (fm[5] * v[2] - v[1] * fm[6]) - fm[4] * (fm[1] * v[2] - v[1] * fm[2]) + v[0] * (fm[1] * fm[6] - fm[5] * fm[2])) / det;
                }
                MF(ms) = (f32)lc[0]; MF(ms + 4) = (f32)lc[1]; MF(ms + 8) = (f32)lc[2]; MF(ms + 12) = (f32)lrange(0.05, 10.0);
                M32(ms + 0x10) = g; M32(ms + 0x14) = 0; M32(ms + 0x18) = rnd() % 16; M32(ms + 0x1C) = g; M32(ms + 0x20) = rnd() % 16;
                const u32 vf = rnd() % 12 == 0 ? 0x00010000u : rnd() & 1;
                M32(VTXL + 8 * g) = vf; M32(VTXL + 8 * g + 4) = VTXD + 0x20 * g;
                st[g] = rnd() % 5 == 0 ? 1 | (rnd() & 0x422) : rnd() % 3 == 0 ? rnd() & 0x422 : 0;
                rep_done[g] = 0;
                double bh[3]; const u32 bw = M32(VTXD + 0x20 * g + 0x10) = brnd() % 3 ? box_rand(bh) : 0;
                const int bx = dc_meshcull_test(ms, mtx1) == 0 && dc_meshcull_box(ms, mtx1, bw) > 0;
                pred[g] = !(st[g] & 1) && !(vf & 0x00FF0000u) && (dc_meshcull_test(ms, mtx1) > 0 || bx); c_box += pred[g] && bx;
                if (reached && !(st[g] & 1) && !pred[g]) allskip = 0;
            }
        }
        const int expect = allskip && !(flags & 0x1101u);
        snap(snap0);
        const struct dc_meshcull_stats s0 = dc_meshcull_st;
        for (u32 i = 0; i < g; i++) M32(NSTAT + 4 * i) = st[i];
        pass_ = 0; nlg[0] = 0; foreign_ret = 0; h_sp = 0; vu_mvp = vu_light = 0;
        const u32 rw = wrapf[which](OBJ, mtx1, NSTAT, mask, flags, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        const struct dc_meshcull_stats s1 = dc_meshcull_st;
        snap(snapw);
        put(snap0);
        for (u32 i = 0; i < g; i++) { M32(NSTAT + 4 * i) = st[i] | (pred[i] ? 1u : 0u); rep_done[i] = 0; }
        pass_ = 1; nlg[1] = 0; foreign_ret = 0; h_sp = 0; vu_mvp = vu_light = 0;
        const u32 rr = realf[which](OBJ, mtx1, NSTAT, mask, flags, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        c_cases++;
        if ((int)(s1.objskip - s0.objskip) != expect || (int)(s1.objdraw - s0.objdraw) != !expect)
            FAIL("object %u case %u: skipped %u, expected %d (mask %x flags %x)", which, it, s1.objskip - s0.objskip, expect, mask, flags);
        if (allskip && (flags & 0x1101u)) c_flagkeep++;
        if (expect) {
            c_skip++;
            if (nlg[0]) FAIL("object %u case %u: skipped but %u calls", which, it, nlg[0]);
            for (u32 k = 0; k < nlg[1]; k++) { const u32 id = lg[1][k][0];
                if (id == 1 || id == 2 || (id >= 7 && id <= 10) || id == 12) { FAIL("object %u case %u: the original reaches a mesh (id %u)", which, it, id); break; } }
            continue;
        }
        c_keep++;
        if (rw != rr) FAIL("object %u case %u: v0 %x != %x", which, it, rw, rr);
        if (nlg[0] != nlg[1] || memcmp(lg[0], lg[1], nlg[0] * sizeof lg[0][0])) FAIL("object %u case %u: call logs differ (%u / %u)", which, it, nlg[0], nlg[1]);
        for (u32 i = 0; i < NCR; i++) {
            const u8 *w = snapw[i], *r = (const u8 *)(uintptr_t)cmp_rng[i][0];
            for (u32 k = 0; k < cmp_rng[i][1]; k++) if (w[k] != r[k]) {
                FAIL("object %u case %u: memory differs at %08x (W %02x, R %02x)", which, it, cmp_rng[i][0] + k, w[k], r[k]); break; }
        }
    }
    /* no node status list: culled sets alone decide */
    M32(OBJ + 0x38) = 1; M32(SUBS) = 0x101; M32(SUBS + 4) = 1; M32(SUBS + 8) = MSETS; M32(VTXL) = 0; M32(MSETS + 0x1C) = 0;
    for (int k = 0; k < 16; k++) MF(PAL + 4 * k) = k % 5 == 0 ? 1.0f : 0.0f;
    MF(MSETS) = 0; MF(MSETS + 4) = 0; MF(MSETS + 8) = 900.0f; MF(MSETS + 12) = 1.0f; M32(D_REPEAT) = 0;
    const u32 k0 = dc_meshcull_st.objskip; nlg[0] = 0; pass_ = 0; h_sp = 0;
    func_00532F30(OBJ, PAL, 0, 0x80000000u, 0x60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    if (dc_meshcull_st.objskip != k0 + 1 || nlg[0]) FAIL("object without a status list not skipped");
    M32(D_REPEAT) = 1; h_sp = 0; rep_done[0] = 1;
    M32(NSTAT) = 1; func_00532A40(OBJ, PAL, NSTAT, 0x80000000u, 0x60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    if (dc_meshcull_st.objskip != k0 + 1) FAIL("object skipped with a repeat pass pending");
    M32(D_REPEAT) = 0;
    /* two sub-objects, one set each: the first in the middle of the picture, the second behind the camera.  A material callback that sets another camera
     * in the first: the second is asked with that one; and the next object with the one of its own time */
    Cam cc = cam_rand(); cc.zn = 1.0; cc.zf = 1000.0; cam_set(cc, 1.0, 1000.0);
    M32(OBJ + 0x38) = 2; M32(SUBS + 0x14) = 0x101; M32(SUBS + 0x18) = 1; M32(SUBS + 0x1C) = MSETS + 0x24;
    for (u32 k = 0; k < 0x24; k += 4) M32(MSETS + k) = 0;
    MF(MSETS + 8) = -50.0f; MF(MSETS + 12) = 1.0f;
    for (u32 k = 0; k < 0x24; k += 4) M32(MSETS + 0x24 + k) = M32(MSETS + k);
    MF(MSETS + 0x24 + 8) = 900.0f;
    const u32 mcb = M32(0x00873D08u);
    for (u32 k = 0; k < 4; k++) {   /* 0: callback, camera left; 1: camera changed in it; 2: by somebody else between two objects; 3: back again */
        if (k == 2) M32(0x00873CD0u) = 1; else M32(0x00873CD0u) = 0;
        M32(0x00873D08u) = 0x00123460u; cb_ortho = k == 1;
        nlg[0] = 0; pass_ = 0; h_sp = 0; rep_done[0] = 1; M32(D_REPEAT) = 0;
        func_00532F30(OBJ, PAL, 0, 0x80000000u, 0x60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        u32 n = 0; for (u32 i = 0; i < nlg[0]; i++) n += lg[0][i][0] == 2;
        if (n != (k == 1 || k == 2 ? 2u : 1u)) FAIL("camera of an object, case %u: %u materials", k, n);
    }
    cb_ortho = 0; M32(0x00873CD0u) = 0; M32(0x00873D08u) = mcb; M32(D_REPEAT) = 0;
    printf("meshcull objects: %ld cases: %ld skipped whole, %ld drawn, %ld all-skipped but kept for their flags\n", c_cases, c_skip, c_keep, c_flagkeep);
    if (c_box < 1000) FAIL("box coverage of the objects too thin (%ld)", c_box);
    if (c_skip < 3000 || c_keep < 3000 || c_flagkeep < 500) FAIL("object coverage too thin");
}

/* ---------------------------------------------------------------- D: instanced
 * The translated func_00533680 (obj, subobj, matrices, status lists, count, mode) with the real 0x523900 / 0x533220.
 * W = wrapped; R = original with bit 0 set in the instance's status list for exactly the (mesh set, instance) pairs
 * the cull takes. Compared: call logs, globals, v0. Modes: matrices in a row or through a pointer list (NULL =
 * instance skipped by the original); with status lists or none (then W runs without and only the logs are compared:
 * the original stores the list pointer). */
#define LP    (HEAP + 0x0C00u)
#define LISTS (HEAP + 0x0D00u)   /* 5 x 0x40 */
#define PTRS  (HEAP + 0x0F00u)
static long d_cases, d_pairs, d_culled, d_hidden, d_null, d_nolist;
static void inst_tests(void) {
    rot_light = env_quiet = 1;
    for (u32 it = 0; it < 40000; it++) {
        seed_case = it + 2000000;
        Cam c = cam_rand(); c.zn = 1.0; c.zf = lrange(200.0, 5000.0);
        cam_set(c, c.zn, c.zf);
        for (u32 a = 0x0089C8B0u; a < 0x0089C900u; a += 4) M32(a) = rnd() % 4 == 0;
        M32(0x0089C870u) = M32(0x0089C878u) = 0xFFFFFFFFu;
        M32(D_REPEAT) = 0;
        const u32 nset = 1 + rnd() % 6, ninst = 1 + rnd() % 5, mode = rnd() % 2, nolist = it % 8 == 0;
        M32(0x00872884u) = it % 3 ? 0x0051E560u : 0x00123450u;   /* the game's environment function, or one that reads all of the matrix */
        const u32 sub = SUBS + 0x14 * (rnd() % 4), subidx = (sub - SUBS) / 0x14;
        for (u32 a = OBJ; a < OBJ + 0x40; a += 4) M32(a) = 0;
        M32(OBJ + 0x14) = MATL; M32(OBJ + 0x18) = 16; M32(OBJ + 0x1C) = VTXL; M32(OBJ + 0x24) = PRIML;
        M32(OBJ + 0x38) = 4; M32(OBJ + 0x3C) = SUBS;
        M32(sub) = (rnd() & 0x1FF) | 0x100; M32(sub + 4) = nset; M32(sub + 8) = MSETS;
        M32(D_OBJ) = OBJ; M32(D_SUBIDX) = subidx;
        u32 mx[5], st[5][16]; int pred[5][16];
        for (u32 k = 0; k < ninst; k++) {
            double m[16]; mat_rand(m, rnd() % 3 == 0);
            m[12] = range(-50, 50); m[13] = range(-50, 50); m[14] = range(-100, 20);
            for (int q = 0; q < 16; q++) MF(PAL + 0x40 * k + 4 * q) = (f32)m[q];
            if (k && rnd() % 2) {   /* the rotation of the one before, at times but for one number */
                for (u32 q = 0; q < 11; q++) if (q % 4 != 3) M32(PAL + 0x40 * k + 4 * q) = M32(PAL + 0x40 * (k - 1) + 4 * q);
                if (rnd() % 3 == 0) M32(PAL + 0x40 * k + 4 * (rnd() % 3 + 4 * (rnd() % 3))) ^= 1;
                if (rnd() % 8 == 0) MF(PAL + 0x40 * k + 4 * (3 + 4 * (rnd() % 3))) = 0.25f;
            }
            mx[k] = PAL + 0x40 * k;
            if (!mode && rnd() % 6 == 0) { mx[k] = 0; d_null++; }
            M32(PTRS + 4 * k) = mx[k]; M32(LP + 4 * k) = LISTS + 0x40 * k;
        }
        u32 np = 0, ne = 0;
        for (u32 i = 0; i < nset; i++) {
            const u32 ms = MSETS + 0x24 * i, a = rnd() % ninst;   /* aimed through one instance's matrix */
            double fm[16]; for (int q = 0; q < 16; q++) fm[q] = MF(PAL + 0x40 * a + 4 * q);
            const double d = lrange(0.3, c.zf * 1.6) * (rnd() % 4 == 0 ? -1.0 : 1.0);
            const double v[3] = { range(-2, 2) * tan(c.fovy / 2) * c.aspect * fabs(d) - fm[12], range(-2, 2) * tan(c.fovy / 2) * fabs(d) - fm[13], -d - fm[14] };
            const double det = fm[0] * (fm[5] * fm[10] - fm[9] * fm[6]) - fm[4] * (fm[1] * fm[10] - fm[9] * fm[2]) + fm[8] * (fm[1] * fm[6] - fm[5] * fm[2]);
            double lc[3] = { 0, 0, 0 };
            if (fabs(det) > 1e-9) {
                lc[0] = (v[0] * (fm[5] * fm[10] - fm[9] * fm[6]) - fm[4] * (v[1] * fm[10] - fm[9] * v[2]) + fm[8] * (v[1] * fm[6] - fm[5] * v[2])) / det;
                lc[1] = (fm[0] * (v[1] * fm[10] - fm[9] * v[2]) - v[0] * (fm[1] * fm[10] - fm[9] * fm[2]) + fm[8] * (fm[1] * v[2] - v[1] * fm[2])) / det;
                lc[2] = (fm[0] * (fm[5] * v[2] - v[1] * fm[6]) - fm[4] * (fm[1] * v[2] - v[1] * fm[2]) + v[0] * (fm[1] * fm[6] - fm[5] * fm[2])) / det;
            }
            MF(ms) = (f32)lc[0]; MF(ms + 4) = (f32)lc[1]; MF(ms + 8) = (f32)lc[2]; MF(ms + 12) = (f32)lrange(0.05, 40.0);
            M32(ms + 0x10) = i; M32(ms + 0x14) = rnd() % 16; M32(ms + 0x18) = rnd() % 16; M32(ms + 0x1C) = i; M32(ms + 0x20) = rnd() % 16;
            const u32 vf = rnd() % 8 == 0 ? 0x00010000u : rnd() & 1;
            M32(VTXL + 8 * i) = vf; M32(VTXL + 8 * i + 4) = VTXD + 0x20 * i;
            rep_done[i] = 0;
            M32(D_MSIDX) = i;                                    /* the material stub's verdict for this set (0: the set is skipped) */
            const int matok = (hsh(1) >> 8) % 6 != 0;
            for (u32 k = 0; k < ninst; k++) {
                st[k][i] = nolist ? 0 : rnd() % 5 == 0 ? 1 | (rnd() & 0x22) : rnd() % 3 == 0 ? rnd() & 0x22 : 0;
                const int el = mx[k] && !(st[k][i] & 1) && !(vf & 0x00FF0000u);
                pred[k][i] = el && dc_meshcull_test(ms, mx[k]) > 0;
                d_pairs++; d_hidden += st[k][i] & 1; np += matok && pred[k][i]; ne += matok && el;
            }
        }
        d_culled += np; d_nolist += nolist;
        const u32 a2 = mode ? PAL : PTRS;
        snap(snap0);
        const struct dc_meshcull_stats s0 = dc_meshcull_st;
        for (u32 k = 0; k < ninst; k++) for (u32 i = 0; i < 16; i++) M32(LISTS + 0x40 * k + 4 * i) = i < nset ? st[k][i] : 0;
        pass_ = 0; nlg[0] = 0; foreign_ret = 0; h_sp = 0; vu_mvp = vu_light = vu_env[2] = vu_env[3] = 0;
        dc_nncull_flat = it % 4 ? it / 4 % (ninst + 1) : 0; flat_lists = nolist ? 0 : LISTS;   /* so many small ones at the end */
        const u32 rw = func_00533680(OBJ, sub, a2, nolist ? 0 : LP, ninst, mode, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        dc_nncull_flat = 0;
        const u32 fw = foreign_ret;
        const struct dc_meshcull_stats s1 = dc_meshcull_st;
        snap(snapw);
        put(snap0);
        for (u32 k = 0; k < ninst; k++) for (u32 i = 0; i < 16; i++) M32(LISTS + 0x40 * k + 4 * i) = i < nset ? st[k][i] | (pred[k][i] ? 1u : 0u) : 0;
        for (u32 i = 0; i < nset; i++) rep_done[i] = 0;
        pass_ = 1; nlg[1] = 0; foreign_ret = 0; h_sp = 0; vu_mvp = vu_light = vu_env[2] = vu_env[3] = 0;
        const u32 rr = __real_func_00533680(OBJ, sub, a2, LP, ninst, mode, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        d_cases++;
        const u32 dcull = (s1.cull_near - s0.cull_near) + (s1.cull_far - s0.cull_far) + (s1.cull_side - s0.cull_side);
        (void)rw; (void)rr;   /* its only caller writes v0 next */
        if (fw || foreign_ret) FAIL("instanced case %u: a foreign reset call was culled", it);
        if (nlg[0] != nlg[1] || memcmp(lg[0], lg[1], nlg[0] * sizeof lg[0][0]))
            FAIL("instanced case %u: call logs differ (%u / %u entries, %u predicted culls, %u sets x %u instances, mode %u)", it, nlg[0], nlg[1], np, nset, ninst, mode);
        if (dcull != np) FAIL("instanced case %u: %u culls counted, %u predicted", it, dcull, np);
        /* a set the material stub skips reaches no instance: its pairs are neither tested nor counted */
        if (s1.tested - s0.tested != ne) FAIL("instanced case %u: %u tests, %u eligible pairs", it, s1.tested - s0.tested, ne);
        if (!nolist) for (u32 i = 0; i < NCR; i++) {
            const u8 *w = snapw[i], *r = (const u8 *)(uintptr_t)cmp_rng[i][0];
            for (u32 k = 0; k < cmp_rng[i][1]; k++) if (w[k] != r[k]) {
                FAIL("instanced case %u: memory differs at %08x (W %02x, R %02x)", it, cmp_rng[i][0] + k, w[k], r[k]); break; }
        }
    }
    printf("meshcull instanced: %ld cases, %ld (mesh set, instance) pairs: %ld culled, %ld hidden by status, %ld instances "
           "without a matrix, %ld cases without status lists, %ld meshes like the one before, %ld of them with an environment map, %ld flat in %ld tags\n", d_cases, d_pairs, d_culled, d_hidden, d_null, d_nolist, d_next, d_env, d_flatn, d_flat);
    rot_light = env_quiet = 0; M32(0x00872884u) = 0x00123450u;
    if (d_culled < 5000 || d_hidden < 5000 || d_null < 1000 || d_nolist < 1000 || d_next < 1500 || d_env < 300 || d_flat < 150) FAIL("instanced coverage too thin");
}

/* ---------------------------------------------------------------- E: skinned cull math */
static void sphere_vals(const Pl *pl, u32 mx, u32 ms, double *val, double *mar) {
    double fm[16], fc[3]; for (int k = 0; k < 16; k++) fm[k] = MF(mx + 4 * k);
    for (int k = 0; k < 3; k++) fc[k] = MF(ms + 4 * k);
    const double fr = MF(ms + 12);
    double cv[3]; for (int k = 0; k < 3; k++) cv[k] = fm[12 + k] + fm[k] * fc[0] + fm[4 + k] * fc[1] + fm[8 + k] * fc[2];
    for (int i = 0; i < 6; i++) {
        const double *n = pl[i].n;
        double an[3]; for (int k = 0; k < 3; k++) an[k] = fm[4 * k] * n[0] + fm[4 * k + 1] * n[1] + fm[4 * k + 2] * n[2];
        const double ext = fr * sqrt(an[0] * an[0] + an[1] * an[1] + an[2] * an[2]);
        val[i] = n[0] * cv[0] + n[1] * cv[1] + n[2] * cv[2] + pl[i].d - ext;
        mar[i] = val[i] - (0.03 * ext + 3e-4 * (fabs(cv[0]) + fabs(cv[1]) + fabs(cv[2])));
    }
}
static long e_cases, e_cull[4], e_tight, e_oneinside, e_straddle, e_diff, e_points;
static void skin_math_tests(void) {
    for (long it = 0; it < 300000; it++) {
        static Cam c; static Pl pl[6];
        if (it % 16 == 0) { c = cam_rand(); cam_set(c, c.zn, c.zf); planes(c, pl); }
        const u32 nb = 1 + rnd() % 6, mode = rnd() % 5, pcommon = rnd() % 6, odd = rnd() % nb;
        const int kind = rnd() % 3;
        const double rad = lrange(0.01, 50.0);
        const double lc[3] = { range(-30, 30), range(-30, 30), range(-30, 30) };
        MF(MS1) = (f32)lc[0]; MF(MS1 + 4) = (f32)lc[1]; MF(MS1 + 8) = (f32)lc[2]; MF(MS1 + 12) = (f32)rad;
        const double tx = tan(c.fovy / 2) * c.aspect, ty = tan(c.fovy / 2);
        u32 slot[6]; int allk0 = 1;
        for (u32 b = 0; b < nb; b++) {
            double m[16]; const int kb = rnd() % 4 == 0 ? kind : 0; mat_rand(m, kb); allk0 &= kb == 0;
            double sm = 0; for (int k = 0; k < 12; k++) sm += m[k] * m[k];
            sm = sqrt(sm / 3.0);
            /* aim: 0..5 outside that plane, 6 inside, 7 cutting the common plane, 8 anywhere */
            u32 aim = mode == 0 ? pcommon : mode == 1 ? (b == odd ? 6 : pcommon) : mode == 2 ? rnd() % 6 :
                      mode == 3 ? (b == odd ? 7 : pcommon) : 8;
            double off = rad * sm * range(1.15, 3.0);
            if (aim == 7) { aim = pcommon; off = rad * sm * range(-0.7, 0.7); }
            double d = lrange(c.zn * 1.5, c.zf * 0.6), vx = range(-0.7, 0.7) * tx * d, vy = range(-0.7, 0.7) * ty * d;
            if (aim == 8) { d = lrange(c.zn * 0.2, c.zf * 1.5) * (rnd() % 6 ? 1 : -1); vx = range(-1.8, 1.8) * tx * fabs(d); vy = range(-1.8, 1.8) * ty * fabs(d); }
            else if (aim == 4) d = c.zn - off;
            else if (aim == 5) d = c.zf + off;
            else if (aim == 0) vx = (c.x1 / c.cx) * tx * d + off * 1.5;
            else if (aim == 1) vx = (c.x0 / c.cx) * tx * d - off * 1.5;
            else if (aim == 2) vy = -(c.y0 / c.cy) * ty * d + off * 1.5;
            else if (aim == 3) vy = -(c.y1 / c.cy) * ty * d - off * 1.5;
            const double v[3] = { vx, vy, -d };
            for (int k = 0; k < 3; k++) m[12 + k] = v[k] - (m[k] * lc[0] + m[4 + k] * lc[1] + m[8 + k] * lc[2]);
            do { slot[b] = rnd() % 16; for (u32 q = 0; q < b; q++) if (slot[q] == slot[b]) slot[b] = 99; } while (slot[b] == 99);
            for (int k = 0; k < 16; k++) MF(PAL + 0x40 * slot[b] + 4 * k) = (f32)m[k];
            M32(MPL + 4 * b) = slot[b];
        }
        const int r = dc_meshcull_skin_test(MS1, PAL, MPL, nb, 16);
        e_cases++; e_cull[r < 0 ? 0 : r]++;
        if (r < 0) { FAIL("skin math: no camera (it %ld)", it); continue; }
        double val[6][6], mar[6][6]; int single = 1, anyin = 0;
        for (u32 b = 0; b < nb; b++) {
            sphere_vals(pl, PAL + 0x40 * slot[b], MS1, val[b], mar[b]);
            double bm = -1e300; for (int i = 0; i < 6; i++) if (val[b][i] > bm) bm = val[b][i];
            if (!(bm > 0)) { single = 0; anyin = 1; }
        }
        double best = -1e300, bestrel = -1e300; int bi = -1;
        for (int i = 0; i < 6; i++) {
            double mn = 1e300, mr = 1e300;
            for (u32 b = 0; b < nb; b++) { if (val[b][i] < mn) mn = val[b][i]; if (mar[b][i] < mr) mr = mar[b][i]; }
            if (mn > best) { best = mn; bi = i; }
            if (mr > bestrel) bestrel = mr;
        }
        if (r > 0 && !(best > 0.0)) FAIL("skin math: culled (%d) with no common outside plane: it %ld mode %u nb %u best %g", r, it, mode, nb, best);
        if (r > 0) {   /* the plane class reported is one that holds */
            double cls = -1e300;
            for (int i = 0; i < 6; i++) { if ((r == 1) != (i == 4) || (r == 2) != (i == 5)) continue;
                double mn = 1e300; for (u32 b = 0; b < nb; b++) if (val[b][i] < mn) mn = val[b][i];
                if (mn > cls) cls = mn; }
            if (!(cls > 0.0)) FAIL("skin math: cull code %d does not hold: it %ld", r, it);
            for (int q = 0; q < 6; q++) {   /* blended points, as the program blends */
                double pp[3], l; do { l = 0; for (int k = 0; k < 3; k++) { pp[k] = range(-1, 1); l += pp[k] * pp[k]; } } while (l > 1.0);
                for (int k = 0; k < 3; k++) pp[k] = MF(MS1 + 4 * k) + pp[k] * MF(MS1 + 12);
                const u32 A = PAL + 0x40 * slot[rnd() % nb], B = PAL + 0x40 * slot[rnd() % nb];
                const double w = q == 0 ? 0.0 : q == 1 ? 1.0 : urand();
                double P[3];
                for (int k = 0; k < 3; k++) {
                    const double a = MF(A + 0x30 + 4 * k) + MF(A + 4 * k) * pp[0] + MF(A + 0x10 + 4 * k) * pp[1] + MF(A + 0x20 + 4 * k) * pp[2];
                    const double b2 = MF(B + 0x30 + 4 * k) + MF(B + 4 * k) * pp[0] + MF(B + 0x10 + 4 * k) * pp[1] + MF(B + 0x20 + 4 * k) * pp[2];
                    P[k] = a * (1.0 - w) + b2 * w;
                }
                int out = 0;
                for (int i = 0; i < 6; i++) out |= pl[i].n[0] * P[0] + pl[i].n[1] * P[1] + pl[i].n[2] * P[2] + pl[i].d > 0.0;
                e_points++;
                if (!out) { FAIL("skin math: a blended point of a culled set is inside the frustum: it %ld", it); break; }
            }
        }
        if (allk0 && bestrel > 0.0) { e_tight++; if (r == 0) FAIL("skin math: kept a set outside plane %d by the margin under every bone: it %ld nb %u", bi, it, nb); }
        if (mode == 1 && anyin) e_oneinside++;
        if (mode == 3 && !(best > 0.0)) e_straddle++;
        if (single && nb > 1 && !(best > 0.0)) e_diff++;   /* every bone alone would be culled, but by different planes */
    }
    /* fixed controls: identity bones, sphere far to the right; one bone moved */
    Cam c = cam_rand(); c.x0 = -c.cx; c.x1 = c.cx; c.y0 = -c.cy; c.y1 = c.cy; c.zn = 1; c.zf = 1000; c.fovy = 1.0; c.aspect = 1.3;
    cam_set(c, c.zn, c.zf);
    for (u32 b = 0; b < 16; b++) { for (int k = 0; k < 16; k++) MF(PAL + 0x40 * b + 4 * k) = k % 5 == 0 ? 1.0f : 0.0f; MF(PAL + 0x40 * b + 0x30) = 500.0f; MF(PAL + 0x40 * b + 0x38) = -50.0f; }
    for (u32 b = 0; b < 32; b++) M32(MPL + 4 * b) = b % 4;
    MF(MS1) = 0; MF(MS1 + 4) = 0; MF(MS1 + 8) = 0; MF(MS1 + 12) = 2.0f;
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 4, 16) != 3) FAIL("skin control: four bones to the right not culled");
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 28, 16) != 3) FAIL("skin control: 28 bones not culled");
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 0, 16) > 0 || dc_meshcull_skin_test(MS1, PAL, MPL, 29, 16) > 0) FAIL("skin control: culled with 0 / 29 bones");
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 4, 3) > 0) FAIL("skin control: culled with a palette index outside the palette");
    MF(PAL + 0x40 * 3 + 0x30) = 0.0f;                                   /* bone 3 in front of the camera */
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 4, 16) != 0) FAIL("skin control: culled with one bone inside");
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 3, 16) != 3) FAIL("skin control: the bone inside is not referenced, yet kept");
    MF(PAL + 0x40 * 3 + 0x30) = -500.0f;                                /* bone 3 off the left edge: another plane */
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 4, 16) != 0) FAIL("skin control: culled with bones beyond opposite edges");
    MF(PAL + 0x40 * 3 + 0x30) = 50.0f * (f32)(tan(0.5) * 1.3);          /* bone 3: centre on the right edge */
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 4, 16) != 0) FAIL("skin control: culled with a bone cutting the plane");
    MF(PAL + 0x40 * 3 + 0x30) = 500.0f;
    if (dc_meshcull_skin_test(MS1, PAL, MPL, 4, 16) != 3) FAIL("skin control: not culled after restoring the bone");
    static const u32 badw[] = { 0x7FC00000u, 0x7F800000u, 0xFF800000u };
    static const u32 bado[] = { 0x00, 0x14, 0x28, 0x30, 0x38 };
    for (unsigned i = 0; i < 3; i++) for (unsigned k = 0; k < 5; k++) {
        const u32 a = PAL + 0x40 * 2 + bado[k], sv = M32(a);
        M32(a) = badw[i]; if (dc_meshcull_skin_test(MS1, PAL, MPL, 4, 16) > 0) FAIL("skin control: culled with bone word +%x = %08x", bado[k], badw[i]);
        M32(a) = sv;
    }
    M32(D_ORTHO) = 1; if (dc_meshcull_skin_test(MS1, PAL, MPL, 4, 16) > 0) FAIL("skin control: culled under an orthographic projection"); M32(D_ORTHO) = 0;
    printf("meshcull skin math: %ld cases: kept %ld, near %ld, far %ld, side %ld; %ld outside by the margin, %ld with one bone "
           "inside, %ld with a bone cutting the plane, %ld with every bone outside but no common plane; %ld blended points\n",
           e_cases, e_cull[0], e_cull[1], e_cull[2], e_cull[3], e_tight, e_oneinside, e_straddle, e_diff, e_points);
    if (e_cull[1] < 1000 || e_cull[2] < 1000 || e_cull[3] < 1000 || e_cull[0] < 1000 || e_tight < 1000 || e_oneinside < 1000 ||
        e_straddle < 1000 || e_diff < 1000) FAIL("skin math coverage too thin");
}

/* ---------------------------------------------------------------- F: skinned loops */
#define TBL (HEAP + 0x4000u)
static long f_cases, f_sets, f_culled, f_prim, f_rep, f_fmt;
static void skin_loop_tests(void) {
    typedef u32 (*LF)(FA);
    static const LF wrapf[2] = { func_005233A0, func_0052C2E0 }, realf[2] = { __real_func_005233A0, __real_func_0052C2E0 };
    /* program tables D_0076A2B0 / D_0076AF30 [key >> 8] -> [key & 0x7F] -> microcode id */
    for (u32 a = 0x0076A2B0u; a < 0x0076BF30u; a += 4) M32(a) = TBL;
    for (u32 k = 0; k < 128; k++) M32(TBL + 4 * k) = 0x00700000u + 0x100 * k;
    M32(0x00873C90u) = PAL + 0x40 * 5;   /* gp-0x42E0: the environment matrix */
    for (u32 it = 0; it < 60000; it++) {
        const u32 which = it % 2;
        seed_case = it + 3000000;
        Cam c = cam_rand(); c.zn = 1.0; c.zf = lrange(200.0, 5000.0);
        cam_set(c, c.zn, c.zf);
        for (u32 a = 0x0089C8B0u; a < 0x0089C900u; a += 4) M32(a) = rnd() % 8 == 0;
        static const u32 f924[10] = { 0, 0, 0, 0, 0, 1, 2, 4, 8, 0x20 }, f924b[4] = { 0x40, 0x50, 0x60, 0x70 };
        M32(0x0089C8E4u) = rnd() % 12 == 0 ? f924b[rnd() % 4] : f924[rnd() % 10];   /* -0x371C -> D_0089C924 in 0x52BEB0 */
        static const u32 mst[8] = { 0, 0, 0, 0, 0, 0x10000, 0x100, 0x1C000 };
        M32(0x0089C938u) = mst[rnd() % 8];
        M32(0x0089C940u) = rnd() % 5 == 0;
        static const u32 keys[4] = { 0xFFFFFFFFu, 0x820, 0x860, 0x10820 };
        M32(0x0089C954u) = keys[rnd() % 4];
        M32(0x0089C870u) = M32(0x0089C878u) = 0xFFFFFFFFu;
        M32(D_REPEAT) = 0;
        const u32 nset = 1 + rnd() % 10, sub = SUBS + 0x14 * (rnd() % 4), subidx = (sub - SUBS) / 0x14;
        for (u32 a = OBJ; a < OBJ + 0x40; a += 4) M32(a) = 0;
        M32(OBJ + 0x14) = MATL; M32(OBJ + 0x18) = 16; M32(OBJ + 0x1C) = VTXL; M32(OBJ + 0x24) = PRIML;
        M32(OBJ + 0x34) = rnd() % 12 ? 16 : 12; M32(OBJ + 0x38) = 4; M32(OBJ + 0x3C) = SUBS;
        M32(sub) = (rnd() & 0x1FF) | 0x200; M32(sub + 4) = nset; M32(sub + 8) = MSETS;
        M32(D_OBJ) = OBJ; M32(D_SUBIDX) = subidx;
        const int use_list = rnd() % 4 != 0;
        /* bones 0..11 take the anchor outside one plane, 12 / 13 inside, 14 / 15 outside another plane */
        const u32 pcommon = rnd() % 6, pother = (pcommon + 1 + rnd() % 5) % 6;
        const double anc[3] = { range(-30, 30), range(-30, 30), range(-30, 30) };
        const double tx = tan(c.fovy / 2) * c.aspect, ty = tan(c.fovy / 2);
        for (u32 b = 0; b < 16; b++) {
            double m[16]; mat_rand(m, rnd() % 4 == 0);
            double sm = 0; for (int k = 0; k < 12; k++) sm += m[k] * m[k];
            sm = sqrt(sm / 3.0);
            const u32 aim = b < 12 ? pcommon : b < 14 ? 6 : pother;
            const double off = 3.0 * sm * range(1.5, 4.0);
            double d = lrange(c.zn * 6.0, c.zf * 0.5), vx = range(-0.5, 0.5) * tx * d, vy = range(-0.5, 0.5) * ty * d;
            if (aim == 4) d = c.zn - off;
            else if (aim == 5) d = c.zf + off;
            else if (aim == 0) vx = (c.x1 / c.cx) * tx * d + off * 1.5;
            else if (aim == 1) vx = (c.x0 / c.cx) * tx * d - off * 1.5;
            else if (aim == 2) vy = -(c.y0 / c.cy) * ty * d + off * 1.5;
            else if (aim == 3) vy = -(c.y1 / c.cy) * ty * d - off * 1.5;
            const double v[3] = { vx, vy, -d };
            for (int k = 0; k < 3; k++) m[12 + k] = v[k] - (m[k] * anc[0] + m[4 + k] * anc[1] + m[8 + k] * anc[2]);
            for (int k = 0; k < 16; k++) MF(PAL + 0x40 * b + 4 * k) = (f32)m[k];
        }
        u32 st[16];
        for (u32 i = 0; i < nset; i++) {
            const u32 ms = MSETS + 0x24 * i, vd = VTXD + 0x20 * i;
            const double rad = lrange(0.05, 2.0);
            MF(ms) = (f32)(anc[0] + range(-0.3, 0.3)); MF(ms + 4) = (f32)(anc[1] + range(-0.3, 0.3)); MF(ms + 8) = (f32)(anc[2] + range(-0.3, 0.3));
            MF(ms + 12) = (f32)rad;
            M32(ms + 0x10) = i; M32(ms + 0x14) = rnd() % 3 ? 0xFFFFFFFFu : rnd() % 16; M32(ms + 0x18) = rnd() % 16; M32(ms + 0x1C) = i; M32(ms + 0x20) = rnd() % 16;
            const u32 prim = rnd() % 8 == 0;
            M32(VTXL + 8 * i) = prim ? 0x00010000u : 0; M32(VTXL + 8 * i + 4) = vd;
            const u32 fr = rnd() % 20, fl = fr < 9 ? 0x11 : fr < 17 ? 0x31 : fr == 17 ? 0x12 : fr == 18 ? 0x32 : 0x21;
            const u32 nm = rnd() % 40 == 0 ? (rnd() % 2 ? 0 : 29) : fl == 0x31 && rnd() % 3 ? 1 : 1 + rnd() % 8;
            const u32 wide = rnd() % 3 == 0;
            M32(vd) = fl; M32(vd + 4) = 1 + rnd() % 900; M32(vd + 8) = vd + 0x14; M32(vd + 0xC) = nm; M32(vd + 0x10) = MPL + 0x20 * i;
            for (u32 k = 0; k < 8; k++) M32(MPL + 0x20 * i + 4 * k) = wide ? rnd() % 16 : rnd() % 12;
            st[i] = rnd() % 6 == 0 ? 1 | (rnd() & 0x422) : rnd() % 5 == 0 ? rnd() & 0x422 : 0;
            if (!use_list) st[i] = 0;
            rep_done[i] = 0;
            f_sets++; f_prim += prim; f_fmt += fl != 0x11 && fl != 0x31;
        }
        snap(snap0);
        const struct dc_meshcull_skin_stats s0 = dc_meshcull_skin;
        const struct dc_meshcull_stats r0 = dc_meshcull_st;
        for (u32 i = 0; i < nset; i++) M32(NSTAT + 4 * i) = st[i];
        skin_mode = 4 + which; pass_ = 0; nlg[0] = 0; mseq = 0; nhide = 0; f_elig = 0; foreign_mat = 0; foreign_ret = 0; h_sp = 0; vu_mvp = vu_light = 0;
        memset(hide, 0, sizeof hide);
        const u32 rw = wrapf[which](OBJ, sub, PAL, use_list ? NSTAT : 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        const u32 fw = foreign_mat | foreign_ret, mw = mseq, elig = f_elig;
        const struct dc_meshcull_skin_stats s1 = dc_meshcull_skin;
        snap(snapw);
        put(snap0);
        for (u32 i = 0; i < nset; i++) { M32(NSTAT + 4 * i) = st[i]; rep_done[i] = 0; }
        pass_ = 1; nlg[1] = 0; mseq = 0; foreign_mat = 0; foreign_ret = 0; h_sp = 0; vu_mvp = vu_light = 0;
        const u32 rr = realf[which](OBJ, sub, PAL, use_list ? NSTAT : 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        for (u32 i = 0; i < 16; i++) f_rep += rep_done[i];
        skin_mode = 0;
        f_cases++; f_culled += nhide;
        const u32 dcull = (s1.cull_near - s0.cull_near) + (s1.cull_far - s0.cull_far) + (s1.cull_side - s0.cull_side);
        if (rw != rr) FAIL("skinned loop %u case %u: v0 %x != %x", which, it, rw, rr);
        if (fw || foreign_mat || foreign_ret) FAIL("skinned loop %u case %u: a foreign material / reset call was culled", which, it);
        if (mw != mseq) FAIL("skinned loop %u case %u: %u / %u material setups", which, it, mw, mseq);
        if (nlg[0] != nlg[1] || memcmp(lg[0], lg[1], nlg[0] * sizeof lg[0][0])) {
            FAIL("skinned loop %u case %u: call logs differ (%u / %u entries, %u culls of %u sets)", which, it, nlg[0], nlg[1], nhide, nset);
            for (u32 k = 0; k < nlg[0] && k < nlg[1] && fails < 3; k++) if (memcmp(lg[0][k], lg[1][k], sizeof lg[0][0])) {
                printf("  first difference at %u: W id %u ms %u %x %x | R id %u ms %u %x %x\n", k, lg[0][k][0], lg[0][k][1], lg[0][k][2], lg[0][k][3], lg[1][k][0], lg[1][k][1], lg[1][k][2], lg[1][k][3]); break; }
        }
        if (dcull != nhide) FAIL("skinned loop %u case %u: %u culls counted, %u predicted", which, it, dcull, nhide);
        if (s1.tested - s0.tested != elig) FAIL("skinned loop %u case %u: %u tests, %u eligible", which, it, s1.tested - s0.tested, elig);
        if (memcmp(&r0, &dc_meshcull_st, sizeof r0)) FAIL("skinned loop %u case %u: the rigid cull ran", which, it);
        for (u32 i = 0; i < NCR; i++) {
            const u8 *w = snapw[i], *r = (const u8 *)(uintptr_t)cmp_rng[i][0];
            for (u32 k = 0; k < cmp_rng[i][1]; k++) if (w[k] != r[k]) {
                FAIL("skinned loop %u case %u: memory differs at %08x (W %02x, R %02x)", which, it, cmp_rng[i][0] + k, w[k], r[k]); break; }
        }
    }
    /* outside a skinned loop the material setups pass through */
    const struct dc_meshcull_skin_stats s0 = dc_meshcull_skin;
    M32(D_OBJ) = OBJ; M32(D_MSIDX) = 0; seed_case = 1; pass_ = 0; nlg[0] = 0;
    for (u32 k = 0; k < 64; k++) { seed_case = k;
        if (__wrap_func_00522D50(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) != ((hsh(1) >> 8) % 6 != 0) ||
            __wrap_func_00522D90(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) != ((hsh(2) >> 8) % 6 != 0)) FAIL("material setup outside a loop changed"); }
    if (memcmp(&s0, &dc_meshcull_skin, sizeof s0)) FAIL("material setup outside a skinned loop was tested");
    if (lost) FAIL("log overflow");
    const struct dc_meshcull_skin_stats *k = &dc_meshcull_skin;
    printf("meshcull skinned loops: %ld cases, %ld mesh sets: %ld culled (leaf skipped), %ld primitive-list, %ld other formats, "
           "%ld repeat passes; not tested: %u render state, %u format, %u mismatch, %u repeat\n", f_cases, f_sets, f_culled, f_prim,
           f_fmt, f_rep, k->state, k->fmt, k->nomatch, k->repeat);
    printf("meshcull skinned loops: culled by render state: 0: %u, 1: %u, 3: %u, 0x10: %u\n", f_state[0], f_state[1], f_state[3], f_state[16]);
    if (f_state[1] < 500 || f_state[3] < 500 || f_state[16] < 500) FAIL("skinned loop coverage of the render states too thin");
    if (f_culled < 5000 || f_prim < 5000 || f_fmt < 5000 || f_rep < 1000 || k->state < 5000 || k->fmt < 5000 || k->nomatch < 1000 ||
        k->repeat < 1000 || k->tested - f_culled < 5000) FAIL("skinned loop coverage too thin");
}

int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { perror("mmap"); return 2; }
    math_tests();
    loop_tests();
    object_tests();
    inst_tests();
    skin_math_tests();
    skin_loop_tests();
    dc_meshcull_report();
    if (fails) { printf("test_meshcull: FAIL (%ld)\n", fails); return 1; }
    printf("test_meshcull: PASS\n");
    return 0;
}
