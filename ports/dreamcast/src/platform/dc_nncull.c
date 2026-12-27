/* Native, exact replacements of the NN object / node view culling (ld --wrap, Makefile GAME_WRAPS), used by every stage:
 * the node walk (dc_drawsub.c), the object tests 0x5169E0 / 0x516B50 / 0x1139B0 and the draw set-up 0x518B00. Same
 * results, same memory writes in the same order as the translation; float operations in its order (product and sum
 * rounded apart: -ffp-contract=off, and -mno-ieee as the translated units). Host test tests/asm_c/test_nncull.sh.
 *
 * func_00516C70 (m): the largest scale of matrix m: sqrt(max |row|^2 + 2 max |row_i . row_j|), 1.0 when that sum is
 *   within 1 +- 1e-4.
 * func_005160C0 (c, m, r): sphere (centre c in m's space, radius r) against the view volume; func_005157C0 (c, m, hx,
 *   hy, hz): the box of half extents h. 0x10 outside; 2 inside; 4 / 8 / 0xC crosses the near / far plane; else 0x20
 *   inside the outer (guard) planes or 0 across them. Inlined: 0x518130, 0x518230 (centre transform), 0x67B078 (fabs).
 *   Near / far 0x89C794 / 0x89C790; planes {A, B} from 0x89C0A0: y, y, x, x, then the outer y, y, x, x (perspective:
 *   A * coordinate + B * z; projection mode 0x873CD0 == 1, parallel: coordinate - A - B). The parallel box test takes
 *   the y radius for the outer x planes, as the original does.
 * func_005165D0 (flags, nodes, n, m, opts, scale): node n's cull word flags[n]; func_00516800 (n, bits): ORs bits into
 *   the words of n, its following siblings and all their children (0x873C10 flags, 0x873C14 nodes of 0x90 bytes).
 *
 * func_005169E0 (object, m): the whole object's sphere, its own transform (+0x30: skip flags 1 / 2 / 8, translate, rotate,
 *   matrix) applied to m first; func_005325B0 (flags, object, m, opts): every node's cull word (0x5165D0), the node's
 *   matrix from its flags (8: m itself, 0x40: moved to its centre, 0x80, else the inverse of its bind matrix). m is not
 *   copied when nothing is applied to it; the copies are float like every reader here.
 *
 * ---- Draw distance of the course and its scenery (user 2026-12-22: "the draw distance should be cut") ----
 * One addition to the game's rules: while a CStageChip draws (dc_nncull_chip, set by the displayer dispatch in
 * dc_gfx_policy.c), the sphere test of its model (0x5169E0 / 0x516B50 -> 0x5160C0) also answers "outside" when the
 * sphere's nearest point is farther from the eye than
 *     NC_DIST_A + NC_DIST_B x its radius.
 * So a model is drawn whole or not at all, small ones go first, and nothing of a cut one is set up. Distance in a
 * straight line: it does not change when the camera turns. A lens longer than the play camera's (cutscenes, p11 >
 * NC_DIST_P11) sees farther by the same factor; a wider one (boost) changes nothing. One rule for every stage.
 * CStageChip owns course, scenery and sky; enemies, rings, springs and gates have classes of their own: "Small
 * objects" below; characters and effects are never cut. Grind rails are part of course models: in the rule, in view from 200 units + 2 radii
 * on. Not touched: the node walk below, and the chip's own test 0x1139B0 (sphere at chip + 0x160):
 * it runs before a sky model is moved to the camera, and "outside" there keeps it from being moved. */
#include <stdint.h>
#include <math.h>
#include <string.h>
#include "dc_xfpoint.h"
#include "dc_nnsphere.h"

#define NC_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define NC_S16(a) (*(volatile int16_t *)(uintptr_t)(a))
#define NC_F(a) (*(const float *)(uintptr_t)(a))
#define NC_P(a) ((const float *)(uintptr_t)(a))
#define NC_FLAGS 0x00873C10u
#define NC_NODES 0x00873C14u
#define NC_MODE  0x00873CD0u
#define NC_NEAR  0x0089C794u
#define NC_FAR   0x0089C790u
#define NC_PL    0x0089C0A0u
#define NC_INLINE static inline __attribute__((always_inline))

/* against near / far: 0x10 outside, else the crossing bits 4 (near) and 8 (far) */
NC_INLINE uint32_t nc_depth(float z, float r) {
    const float n = -NC_F(NC_NEAR), f = -NC_F(NC_FAR);
    if (!(z <= n + r) || z < f - r) return 0x10;
    return (z <= n - r ? 0 : 4) | (z < f + r ? 8 : 0);
}
NC_INLINE float nc_len2(const float *a) { return a[1] * a[1] + a[0] * a[0] + a[2] * a[2]; }
NC_INLINE float nc_absdot(const float *a, const float *b) { return fabsf(a[1] * b[1] + a[0] * b[0] + a[2] * b[2]); }
NC_INLINE float nc_max(float a, float b) { return a <= b ? b : a; }

float __wrap_func_00516C70(uint32_t a0) {
    const float *m = NC_P(a0);
    const float l = nc_max(nc_max(nc_len2(m), nc_len2(m + 4)), nc_len2(m + 8));
    const float d = nc_max(nc_max(nc_absdot(m, m + 4), nc_absdot(m, m + 8)), nc_absdot(m + 4, m + 8));
    const float s = (0.0f + l) + 2.0f * d;
    if (s < 0x1.00068ep+0f && 0x1.fff2e4p-1f < s) return 1.0f;
    return sqrtf(s);
}

typedef struct { float x, y, z; } nc_v3;
NC_INLINE nc_v3 nc_centre(const float *c, const float *m) {   /* func_00518230: the original adds the y product to the x product, the same sum */
    nc_v3 p;
    dc_xfpoint(m, c[0], c[1], c[2], &p.x, &p.y, &p.z);
    return p;
}

/* the four planes at pl against the sphere x, y, z: 0 no distance is over n, 1 one is, 2 one is over r as well (-|r| for n: outside) */
NC_INLINE uint32_t nc_four(const float *pl, nc_v3 p, float n, float r) {
#ifdef __sh__
    float a, b, c, d, e, f, g, h; uint32_t v;   /* the products side by side: ~26 cycles when none is over n */
    __asm__ __volatile__(
        "fmov.s @%[p]+,%[a]\n  fmov.s @%[p]+,%[b]\n"
        "fmov.s @%[p]+,%[c]\n  fmul %[y],%[a]\n"
        "fmov.s @%[p]+,%[d]\n  fmul %[z],%[b]\n"
        "fmov.s @%[p]+,%[e]\n  fmul %[y],%[c]\n"
        "fmov.s @%[p]+,%[f]\n  fmul %[z],%[d]\n"
        "fmov.s @%[p]+,%[g]\n  fmul %[x],%[e]\n"
        "fmov.s @%[p]+,%[h]\n  fmul %[z],%[f]\n"
        "fadd %[a],%[b]\n fmul %[x],%[g]\n fadd %[c],%[d]\n fmul %[z],%[h]\n fadd %[e],%[f]\n"
        "fcmp/gt %[n],%[b]\n bt 1f\n fadd %[g],%[h]\n"
        "fcmp/gt %[n],%[d]\n bt 2f\n fcmp/gt %[n],%[f]\n bt 2f\n fcmp/gt %[n],%[h]\n bt 2f\n"
        "bra 9f\n mov #0,%[v]\n"
        "1: fadd %[g],%[h]\n"
        "2: fcmp/gt %[r],%[b]\n mov #2,%[v]\n bt 9f\n fcmp/gt %[r],%[d]\n bt 9f\n fcmp/gt %[r],%[f]\n bt 9f\n fcmp/gt %[r],%[h]\n bt 9f\n"
        "mov #1,%[v]\n"
        "9:"
        : [p] "+r"(pl), [a] "=&f"(a), [b] "=&f"(b), [c] "=&f"(c), [d] "=&f"(d), [e] "=&f"(e), [f] "=&f"(f), [g] "=&f"(g), [h] "=&f"(h), [v] "=&r"(v)
        : [x] "f"(p.x), [y] "f"(p.y), [z] "f"(p.z), [n] "f"(n), [r] "f"(r), "m"(*(const float (*)[8])pl) : "t");
    return v;
#else
    float c = p.y;
    uint32_t v = 0;
    for (int i = 0; i < 4; i++, pl += 2) {
        const float d = p.z * pl[1] + c * pl[0];
        if (!(d <= r)) return 2;
        if (!(d <= n)) v = 1;
        if (i == 1) c = p.x;
    }
    return v;
#endif
}
static uint32_t nc_sphere(nc_v3 p, float r) {
    const uint32_t dep = nc_depth(p.z, r);
    const float *pl = NC_P(NC_PL), n = -r;
    uint32_t cross = dep;
    if (dep == 0x10) return dep;
    if (NC_W(NC_MODE) != 1) {
        const float *const outer = pl + 8;
        for (float a = -fabsf(r), b = r;; a = b = n, pl = outer) {
            const uint32_t v = nc_four(pl, p, a, b);
            if (pl == outer) return v ? 0 : 0x20;
            if (v == 2) return 0x10;
            if (!(dep | v)) return 2;
            if (dep) return dep;
        }
    }
    float d = p.y - pl[0] - pl[1];
    if (!(d <= r)) return 0x10;
    if (!(d <= n)) cross |= 1;
    d = p.y - pl[2] - pl[3];
    if (d < n) return 0x10;
    if (d < r) cross |= 1;
    d = p.x - pl[4] - pl[5];
    if (!(d <= r)) return 0x10;
    if (!(d <= n)) cross |= 1;
    d = p.x - pl[6] - pl[7];
    if (d < n) return 0x10;
    if (d < r) cross |= 1;
    if (!cross) return 2;
    if (dep) return dep;
    if (!(p.y - pl[8] - pl[9] <= r) || p.y - pl[10] - pl[11] < n || !(p.x - pl[12] - pl[13] <= r) || p.x - pl[14] - pl[15] < n) return 0;
    return 0x20;
}

#define NC_PROJ11 0x0089C6F4u   /* the projection matrix D_0089C6E0, [1][1]: 1 / tan(half the vertical angle) */
#define NC_DIST_A 200.0f
#define NC_DIST_B 2.0f
#define NC_DIST_P11 1.74f
uint32_t dc_nncull_chip;   /* the CStageChip whose draw runs, 0: another class */
uint32_t dc_nncull_dist;   /* models not drawn for the draw distance (report) */
NC_INLINE int nc_past(nc_v3 p, float r) {
    const float p11 = NC_F(NC_PROJ11);
    float lim = NC_DIST_A + (NC_DIST_B + 1.0f) * r;
    if (p11 > NC_DIST_P11) lim *= p11 * (1.0f / NC_DIST_P11);
    return p.x * p.x + p.y * p.y + p.z * p.z > lim * lim;
}
/* ---- Small objects ----
 * Enemies and gimmicks (owner class Enm* / Gim* / StaticGim*, by its RTTI name) in play (mode 4, day and night) are not drawn while the
 * whole owner is under NC_OBJ_PX pixels in radius on the 640 x 480 picture (rings NC_RING_PX): the game's own object test says
 * "outside", as it does for one beside the picture, so nothing of it is set up. Never cut nearer than NC_SEEN units (1.5 s ahead at boost
 * speed, 77 units/s): what the player has to see in time is there whatever its size. The whole owner: the sphere around all models it
 * tested in the last picture (in the view or not; a wheel's cabins, a rope's links), at the distance of the nearest one, so it is drawn whole or not at all.
 * An owner without a last picture is drawn. Back in at 1 / NC_IN of the distance it left at, so that nothing flickers; rings have no
 * identity from one picture to the next (their matrices are listed anew, those in view only): one limit, no hold. Characters, bosses,
 * the HUD's models, every other class and every other mode: untouched. */
#define NC_OBJ_PX  3.0f
#define NC_RING_PX 1.5f
#define NC_IN      1.2f
#define NC_SEEN    116.0f
#define NC_GMODE   0x0087099Cu
uint32_t dc_nncull_own;       /* the owner whose displayer draw runs */
uint32_t dc_nncull_small;     /* objects not drawn for their size (report) */
static uint32_t nc_scope;     /* the object under test in 0x5169E0 / 0x516B50 */
uint32_t dc_nncull_pic;       /* counts pictures (dc_gfx_policy.c frame_tick) */
typedef struct { uint32_t own, pic, out; nc_v3 p; float r, d2; } nc_own_t;   /* p: its first model in this picture; r: sphere around p; d2: nearest */
static nc_own_t nc_owns[128];   /* hashed: two owners in one place are both drawn */
static uint32_t nc_small_name(uint32_t vt) {
    const uint32_t ti = NC_W(vt);
    if (ti < 0x006FF200u || ti >= 0x02000000u || (ti & 3)) return 0;
    const char *s = (const char *)(uintptr_t)NC_W(ti);
    if ((uint32_t)(uintptr_t)s - 0x006FF200u >= 0x01900E00u) return 0;
    if (!strncmp(s, "Static", 6)) s += 6;
    return (!strncmp(s, "Enm", 3) && strncmp(s + 3, "DarkGaia", 8)) || !strncmp(s, "Gim", 3);
}
/* the name of a class is read once, then its answer is kept while the class is tested in every picture (the test runs for each object: vtable,
 * type and name are three cache lines, and up to four compares) */
static struct { uint32_t vt, pic, small; } nc_cls[32];
/* another overlay is loaded (dc_overlay.c): the picture count alone does not show it, no picture may lie between two areas */
void dc_nncull_classes_new(void) { memset(nc_cls, 0, sizeof nc_cls); }
static int nc_small_class(uint32_t own) {
    if (NC_W(NC_GMODE) != 4 || own < 0x00100000u || own >= 0x02000000u) return 0;
    const uint32_t vt = NC_W(own + 0x1C), k = vt * 2654435761u >> 27;
    if (vt < 0x006FF200u || vt >= 0x02000000u || (vt & 3)) return 0;
    if (nc_cls[k].vt != vt || dc_nncull_pic - nc_cls[k].pic > 1) { nc_cls[k].vt = vt; nc_cls[k].small = nc_small_name(vt); }
    nc_cls[k].pic = dc_nncull_pic;
    return (int)nc_cls[k].small;
}
/* the distance from which a sphere of radius r is under px pixels in radius, not below NC_SEEN */
NC_INLINE float nc_small_at(float r, float px) {
    const float d = r * NC_F(NC_PROJ11) * 240.0f / px;
    return d < NC_SEEN ? NC_SEEN : d;
}
/* a model of dc_nncull_own, its sphere p, r in view space: 1 = the owner is not drawn in this picture */
static int nc_small(nc_v3 p, float r) {
    nc_own_t *const e = &nc_owns[dc_nncull_own * 2654435761u >> 25];
    const float d2 = p.x * p.x + p.y * p.y + p.z * p.z;
    const uint32_t age = dc_nncull_pic - e->pic;
    if (e->own == dc_nncull_own && age == 0) {
        const float x = p.x - e->p.x, y = p.y - e->p.y, z = p.z - e->p.z, s = sqrtf(x * x + y * y + z * z) + r;
        if (s > e->r) e->r = s;
        if (d2 < e->d2) e->d2 = d2;
        return (int)e->out;
    }
    if (e->own == dc_nncull_own && age == 1) {
        const float in = nc_small_at(e->r, NC_OBJ_PX * NC_IN), lim = e->out ? in : in * NC_IN;
        e->out = e->d2 > lim * lim;
    } else e->out = 0;
    e->own = dc_nncull_own; e->pic = dc_nncull_pic; e->p = p; e->r = r; e->d2 = d2;
    return (int)e->out;
}
/* c: the centre, at a0 or its resident copy */
static uint32_t nc_test(uint32_t a0, const float *c, uint32_t a1, float r) {
    const nc_v3 p = nc_centre(c, NC_P(a1));
    const uint32_t v = nc_sphere(p, r);
    if (dc_nncull_chip && v != 0x10 && a0 != dc_nncull_chip + 0x160u && NC_W(NC_MODE) != 1 && nc_past(p, r)) {
        dc_nncull_dist++;
        return 0x10;
    }
    if (nc_scope == a0 && !dc_nncull_chip && NC_W(NC_MODE) != 1 && nc_small_class(dc_nncull_own)
        && nc_small(p, r) && v != 0x10) {
        dc_nncull_small++;
        return 0x10;
    }
    return v;
}
uint32_t __wrap_func_005160C0(uint32_t a0, uint32_t a1, float r) { return nc_test(a0, NC_P(a0), a1, r); }

/* a box against the four planes at pl: k = its half axes along y and the centre's y, then the same along x; az, bz, cz, z along z.  0 inside, 1 across
 * one, 2 outside one; outer: across one is enough, the rest is not looked at */
NC_INLINE uint32_t nc_box4(const float *pl, const float *k, float az, float bz, float cz, float z, uint32_t outer) {
#ifdef __sh__
    float A, B, r, s, t, u, a, b, c, q; uint32_t v, n;   /* ~25 cycles a plane */
    __asm__ __volatile__(
        "mov #4,%[n]\n mov #0,%[v]\n"
        "0: fmov.s @%[k]+,%[a]\n fmov.s @%[k]+,%[b]\n fmov.s @%[k]+,%[c]\n fmov.s @%[k]+,%[q]\n"
        "1: fmov.s @%[p]+,%[A]\n fmov.s @%[p]+,%[B]\n fmov %[az],%[r]\n"
        "fmul %[B],%[r]\n   fmov %[a],%[s]\n"
        "fmul %[A],%[s]\n   fmov %[bz],%[t]\n"
        "fmul %[B],%[t]\n   fmov %[b],%[u]\n"
        "fmul %[A],%[u]\n   dt %[n]\n"
        "fadd %[s],%[r]\n   fmov %[cz],%[s]\n"
        "fmul %[B],%[s]\n"
        "fadd %[u],%[t]\n   fmov %[c],%[u]\n"
        "fmul %[A],%[u]\n   fabs %[r]\n"
        "fmul %[z],%[B]\n"
        "fmul %[q],%[A]\n   fabs %[t]\n"
        "fadd %[u],%[s]\n"
        "fadd %[t],%[r]\n"
        "fadd %[A],%[B]\n"
        "fabs %[s]\n"
        "fadd %[s],%[r]\n"
        "fcmp/gt %[r],%[B]\n bt 8f\n"
        "fneg %[r]\n"
        "fcmp/gt %[r],%[B]\n bt 5f\n"
        "4: tst #1,%[n]\n bf 1b\n tst %[n],%[n]\n bf 0b\n bt 9f\n"
        "5: tst %[w],%[w]\n bt/s 4b\n mov #1,%[v]\n bra 9f\n nop\n"
        "8: mov #2,%[v]\n"
        "9:"
        : [p] "+r"(pl), [k] "+r"(k), [A] "=&f"(A), [B] "=&f"(B), [r] "=&f"(r), [s] "=&f"(s), [t] "=&f"(t), [u] "=&f"(u),
          [a] "=&f"(a), [b] "=&f"(b), [c] "=&f"(c), [q] "=&f"(q), [v] "=&r"(v), [n] "=&z"(n)
        : [az] "f"(az), [bz] "f"(bz), [cz] "f"(cz), [z] "f"(z), [w] "r"(outer), "m"(*(const float (*)[8])pl), "m"(*(const float (*)[8])k) : "t");
    return v;
#else
    uint32_t v = 0;
    for (int j = 0; j < 4; j++, pl += 2) {
        if (j == 2) k += 4;
        const float A = pl[0], B = pl[1];
        const float r = fabsf(az * B + k[0] * A) + fabsf(bz * B + k[1] * A) + fabsf(cz * B + k[2] * A), d = z * B + k[3] * A;
        if (!(d <= r)) return 2;
        if (!(d <= -r)) { v = 1; if (outer) return 1; }
    }
    return v;
#endif
}
uint32_t __wrap_func_005157C0(uint32_t a0, uint32_t a1, float hx, float hy, float hz) {
    const float *m = NC_P(a1), *pl = NC_P(NC_PL);
    const nc_v3 p = nc_centre(NC_P(a0), m);
    const float az = hx * m[2], bz = hy * m[6], cz = hz * m[10];
    const uint32_t dep = nc_depth(p.z, fabsf(az) + fabsf(bz) + fabsf(cz));
    uint32_t cross = dep;
    if (dep == 0x10) return dep;
    if (NC_W(NC_MODE) != 1) {
        const float k[8] = {hx * m[1], hy * m[5], hz * m[9], p.y, hx * m[0], hy * m[4], hz * m[8], p.x};   /* y, x */
        for (uint32_t outer = 0;; outer = 1, pl += 8) {
            const uint32_t v = nc_box4(pl, k, az, bz, cz, p.z, outer);
            if (outer) return v ? 0 : 0x20;
            if (v == 2) return 0x10;
            if (!(dep | v)) return 2;
            if (dep) return dep;
        }
    }
    const float rx = fabsf(hx * m[0]) + fabsf(hy * m[4]) + fabsf(hz * m[8]);
    const float ry = fabsf(hx * m[1]) + fabsf(hy * m[5]) + fabsf(hz * m[9]);
    float d = p.x - pl[4] - pl[5];
    if (!(d <= rx)) return 0x10;
    if (!(d <= -rx)) cross |= 1;
    d = p.x - pl[6] - pl[7];
    if (d < -rx) return 0x10;
    if (d < rx) cross |= 1;
    d = p.y - pl[0] - pl[1];
    if (!(d <= ry)) return 0x10;
    if (!(d <= -ry)) cross |= 1;
    d = p.y - pl[2] - pl[3];
    if (d < -ry) return 0x10;
    if (d < ry) cross |= 1;
    if (!cross) return 2;
    if (dep) return dep;
    if (!(p.y - pl[8] - pl[9] <= ry) || p.y - pl[10] - pl[11] < -ry || !(p.x - pl[12] - pl[13] <= ry) || p.x - pl[14] - pl[15] < -ry) return 0;
    return 0x20;
}

uint32_t __wrap_func_00516800(uint32_t n, uint32_t bits) {
    for (;;) {
        const uint32_t nd = NC_W(NC_NODES) + n * 0x90u, f = NC_W(NC_FLAGS) + n * 4u;
        NC_W(f) = NC_W(f) | bits;
        const int32_t child = NC_S16(nd + 8);
        if (child != -1) __wrap_func_00516800((uint32_t)child, bits);
        const int32_t next = NC_S16(nd + 0xA);
        if (next == -1) return 0;
        n = (uint32_t)next;
    }
}

uint32_t __wrap_func_005165D0(uint32_t flags, uint32_t nodes, uint32_t n, uint32_t m, uint32_t opts, float scale) {
    const uint32_t f = flags + n * 4u, nd = nodes + n * 0x90u;
    NC_W(NC_FLAGS) = flags; NC_W(NC_NODES) = nodes;
    const uint32_t w = NC_W(f);
    if (w & 0x401) return 0;
    if (NC_W(nd) & 0x10) NC_W(f) = w | 1;
    const uint32_t t = NC_W(nd);
    if (t & 0x20) {
        NC_W(f) = NC_W(f) | 1;
        const int32_t child = NC_S16(nd + 8);
        if (child != -1) __wrap_func_00516800((uint32_t)child, 1);
        return 0;
    }
    if (!opts || (NC_S16(nd + 4) == -1 && !(opts & 8))) return 0;
    uint32_t c = 0;
    if ((t & 0x600000u) == 0x200000u && !(opts & 0x20))
        c = __wrap_func_005157C0(nd + 0x70, m, NC_F(nd + 0x84), NC_F(nd + 0x88), NC_F(nd + 0x8C));
    else {
        const float r = NC_F(nd + 0x7C);
        if (!(0.0f == r)) c = nc_sphere(nc_centre(NC_P(nd + 0x70), NC_P(m)), r * (opts & 0x10 ? __wrap_func_00516C70(m) : scale));
    }
    c |= NC_W(f);
    NC_W(f) = c;
    if (!(c & 0x10)) return 0;
    c |= opts & 2 ? 0x400 : 1;
    NC_W(f) = c;
    if (opts & 8) {
        const int32_t child = NC_S16(nd + 8);
        if (child != -1) __wrap_func_00516800((uint32_t)child, c);
    }
    return 0;
}

uint32_t func_005184C0(uint32_t d, uint32_t a, uint32_t b);
uint32_t func_0051A0B0(uint32_t m, float x, float y, float z);
uint32_t func_00519A10(uint32_t m, uint32_t x, uint32_t y, uint32_t z), func_00519BD0(uint32_t m, uint32_t x, uint32_t y, uint32_t z);
uint32_t func_00519D90(uint32_t m, uint32_t x, uint32_t y, uint32_t z);
uint32_t func_00518450(uint32_t d, uint32_t s), func_00518310(uint32_t d, uint32_t s);
#ifdef __sh__
#define NC_AUTO
#else
#define NC_AUTO static   /* host test: an address below 4 GB */
#endif

uint32_t __wrap_func_005169E0(uint32_t a0, uint32_t a1) {
    NC_AUTO float buf[16] __attribute__((aligned(16)));
    uint32_t f, t = 0, m = a1 & ~15u;
    const float *sph = dc_ns_find(a0, &f);   /* the model file is not read when its sphere is resident */
    dc_ns_check(a0, sph);
    if (!sph) { sph = NC_P(a0); t = NC_W(a0 + 0x30); }
    else if ((f & NS_MOVED) && !(t = dc_ns_root(a0))) t = NC_W(a0 + 0x30);
    if (t && (NC_W(t) & 0xB) != 0xB) {
        for (int i = 0; i < 16; i++) buf[i] = NC_F(m + 4 * i);
        m = (uint32_t)(uintptr_t)buf;
        if (!(NC_W(t) & 1)) func_0051A0B0(m, NC_F(t + 0xC), NC_F(t + 0x10), NC_F(t + 0x14));
        if (!(NC_W(t) & 2)) {
            const uint32_t k = NC_W(t) & 0xF00, x = NC_W(t + 0x18), y = NC_W(t + 0x1C), z = NC_W(t + 0x20);
            if (k == 0x100) func_00519BD0(m, x, y, z);
            else if (k == 0x400) func_00519D90(m, x, y, z);
            else func_00519A10(m, x, y, z);
        }
        if (!(NC_W(t) & 8)) func_005184C0(m, m, t + 0x30);
    }
    const float sc = sph[3];
    if (0.0f == sc) return 0;
    nc_scope = a0;
    const uint32_t r = nc_test(a0, sph, m, sc * __wrap_func_00516C70(m));
    nc_scope = 0;
    return (r & 0x10 ? r | 1 : r) & 3;
}

uint32_t __wrap_func_005325B0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    NC_AUTO float buf[16] __attribute__((aligned(16)));
    const uint32_t b = (uint32_t)(uintptr_t)buf, nodes = NC_W(a1 + 0x30);
    float scale = 1.0f;
    uint32_t nd = nodes;
    for (int32_t i = 0; i < (int32_t)NC_W(a1 + 0x28); i++, nd += 0x90) {
        const uint32_t f = NC_W(nd);
        uint32_t m = b;
        if (f & 8) m = a2 & ~15u;
        else if (f & 0x40) {
            const float x = NC_F(nd + 0x60), y = NC_F(nd + 0x64), z = NC_F(nd + 0x68);
            const float *s = NC_P(a2);
            float *d = buf;
            for (int k = 0; k < 3; k++) {
                const float sx = s[k], sy = s[4 + k], sz = s[8 + k];
                d[k] = sx; d[4 + k] = sy; d[8 + k] = sz;
                d[12 + k] = s[12 + k] - (sy * y + sx * x + sz * z);
            }
            buf[3] = 0.0f; buf[7] = 0.0f; buf[11] = 0.0f; buf[15] = 1.0f;
        } else {
            if (f & 0x80) func_00518450(b, nd + 0x30); else func_00518310(b, nd + 0x30);
            func_005184C0(b, a2, b);
        }
        if (!i && a3) scale = __wrap_func_00516C70(m);
        __wrap_func_005165D0(a0, nodes, (uint32_t)i, m, a3, scale);
    }
    return 0;
}

extern uint32_t __real_func_00516B50(uint32_t, uint32_t, uint32_t, float) __attribute__((weak));
uint32_t __wrap_func_00516B50(uint32_t a0, uint32_t a1, uint32_t a2, float f12) {
    nc_scope = a0;
    const uint32_t r = __real_func_00516B50(a0, a1, a2, f12);
    nc_scope = 0;
    return r;
}

/* func_005339B0 (object, matrix pointers, node status, mask, flags, count, repeat): every mesh set of the object once per instance; its only
 * caller is StaticGimRing's draw. The rings too small to see leave the list; the others keep their order. */
extern uint32_t __real_func_005339B0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) __attribute__((weak));
uint32_t __wrap_func_005339B0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2) {
    if (a2 || (int32_t)t1 <= 0 || t1 > 512 || NC_W(NC_GMODE) != 4 || NC_W(NC_MODE) == 1) return __real_func_005339B0(a0, a1, a2, a3, t0, t1, t2);
#ifdef __sh__
    uint32_t l[t1];
#else
    static uint32_t l[512];   /* host test: an address below 4 GB */
#endif
    uint32_t n = 0, f;
    const float *sph = dc_ns_find(a0, &f);
    if (!sph) sph = NC_P(a0);
    for (uint32_t i = 0; i < t1; i++) {
        const uint32_t m = NC_W(a1 + 4 * i);
        const nc_v3 p = nc_centre(sph, NC_P(m));
        const float lim = nc_small_at(sph[3] * __wrap_func_00516C70(m), NC_RING_PX);
        if (p.x * p.x + p.y * p.y + p.z * p.z > lim * lim) dc_nncull_small++;
        else l[n++] = m;
    }
    return n ? __real_func_005339B0(a0, (uint32_t)(uintptr_t)l, 0, a3, t0, n, t2) : 0;
}
