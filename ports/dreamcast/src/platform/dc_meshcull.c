/* Native mesh-set frustum cull at the NN rigid mesh-set loops (ld --wrap, Makefile GAME_WRAPS; docs/VU1.md "Mesh-set
 * cull"). Plain C, no KOS headers: tests/asm_c/test_meshcull.sh runs this file against the translated originals.
 *
 * NN objects (NSOB) are drawn sub-object by sub-object; a rigid sub-object (type bit 0x200 clear) is a list of mesh
 * sets {centre xyz, radius, node, matrix, material, vertex list, primitive list} (0x24 bytes), each a prebuilt VIF
 * packet of ~27 batches. Three loops draw them:
 *   func_00523640 (obj, subobj, matrix palette, node status)   from func_005239A0: M = palette[meshset.matrix]
 *   func_005327C0 (obj, subobj, matrix, node status)           from func_00532A40: M = the one matrix
 *   func_00532C40 (obj, subobj, matrix, node status)           from func_00532F30 (CStageChip, flags 0x60): same
 *   func_0052C660 (obj, subobj, matrix palette, node status)   from func_0052CA90: M = palette[meshset.matrix]
 *   func_00533680 (obj, subobj, matrices, status lists, n, mode) from func_005339B0: instanced, see below
 * Each iteration stores the mesh-set index in D_0089C884 and its node in D_0089C880, then calls the per-mesh reset
 * func_00523900 (status, subobj flags) (func_0052BEB0 in 0x532C40); a non-zero result (node status bit 0: the node
 * is hidden / clipped) skips the mesh set: no material setup, no matrix upload, no packet. The vertices are drawn
 * with D_0089C6E0 (projection, func_00521B10) x M, so M takes the mesh set's sphere to view space.
 *
 * The game tests whole objects (func_005169E0 / 0x516B50 -> 0x5160C0: object sphere against near / far and the four
 * side planes of func_00528C40) and, on the 0x532C40 path only with draw flag 0x10 (which CStageChip does not pass),
 * mesh sets (func_0052C270). Here every mesh set of the three loops gets func_005160C0's "wholly outside" (0x10)
 * test natively, and a culled mesh set takes the game's own hidden-node path: the original reset is called with status
 * | 1, so it does what it does for a hidden node and the loop skips. Nothing else changes: no 0x20 / 0x22 / 4 result
 * (program selection stays as the caller set it).
 *
 * Camera = what this draw uses, read per mesh set: the projection matrix D_0089C6E0 (perspective form of
 * func_00521160 only: w = -z, no shear / offset; anything else is not culled), the view centre D_0089C748 / 74C and
 * the clip rectangle offsets D_0089C798..7A4 (func_00529070) that func_00528C40 turns into the side planes, and the
 * cull near / far D_0089C794 / D_0089C790 (func_005290F0; far already carries DC_GFX_FAR_SCALE, src/pvr/
 * dc_gfx_policy.c: the draw distance cut applies per mesh set). Near = the smaller of the cull near and the
 * projection's, far = the larger of the two. The planes are recomputed here from those words (cached on them), not
 * read from func_00528C40's output, so a stale plane set cannot cull.
 *
 * Conservative: radius x an upper bound of M's largest stretch (Gershgorin bound of M^T M: exact for orthogonal
 * axes) x MC_RAD_K + MC_ABS_K x (|x| + |y| + |z|), so rounding never culls a sphere the exact test keeps.
 * Not culled (the original runs unchanged): node status bit 0 already set, orthographic projection (D_00873CD0 == 1),
 * a non-standard projection, radius <= 0 or not finite, a repeat pass (D_0089C8AC), vertex lists with a primitive
 * list (flags & 0xFF0000: func_0052F940), and any call that does not match the loop state (index, node, sub-object
 * flags, D_0089C894 / D_0089C888 of the enclosing draw). Skinned sub-objects (0x5233A0, 0x52CA90's 0x52C2E0): see
 * "skinned mesh sets" below (per bone, after the material setup).
 * The rigid loops 0x523640 / 0x5327C0 / 0x532C40 / 0x52C660 are native as a whole (mc_loop below); 0x533680 (per
 * instance, reset 0x533220) and the skinned 0x5233A0 / 0x52C2E0 are the translated loops with the cull at a call they make.
 * Mesh-set spheres checked against every vertex of the disc's 8,362 .sno models: 37,797 rigid mesh sets, none outside
 * (tests/asm_c/meshcull_bounds.py).
 * The backend's depth fit sees fewer off-screen vertices (it can only get tighter).
 * A sphere that crosses a plane says little about a long flat mesh, so behind the sphere test the rigid loops ask the mesh's box (mc_box): its half sizes along
 * the axes of the model, about the sphere's centre, one word the converter puts into the vertex list (assets/tools/sno/afs_plugin.py box_word). */
#include <stdint.h>
#include <stdio.h>
#include "dc_hidden.h"
#include "dc_xfpoint.h"
#include "../pvr/dc_stats.h"

#define MC_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define MC_F(a) (*(volatile float *)(uintptr_t)(a))
#define MC_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define MC_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19

#define D_PROJ   0x0089C6E0u   /* projection matrix (16 f32, column major: x' = m[0] x + m[4] y + m[8] z + m[12]) */
#define D_ORTHO  0x00873CD0u   /* gp-0x42A0: projection type, 1 = orthographic */
#define D_CX     0x0089C748u   /* view centre x, y */
#define D_CY     0x0089C74Cu
#define D_RX1    0x0089C798u   /* clip rectangle - centre: right, left, bottom, top */
#define D_RX0    0x0089C79Cu
#define D_RY1    0x0089C7A0u
#define D_RY0    0x0089C7A4u
#define D_FAR    0x0089C790u
#define D_NEAR   0x0089C794u
#define D_NODE   0x0089C880u   /* loop state: node of the mesh set */
#define D_MSIDX  0x0089C884u   /*             mesh-set index */
#define D_SUBIDX 0x0089C888u   /* enclosing draw: sub-object index */
#define D_OBJ    0x0089C894u   /*                 object */
#define D_REPEAT 0x0089C8ACu   /* the loop draws the same mesh set again */
#define D_IMTX   0x0089C898u   /* 0x533680: the matrix of the instance being drawn */

#define MC_RAD_K 1.02f
#define MC_ABS_K 1.0e-4f

struct dc_meshcull_stats { uint32_t tested, cull_near, cull_far, cull_side, nocam, nomatch, objskip, objdraw; } dc_meshcull_st;

static inline int mc_ptr(uint32_t a) { return a >= 0x00100000u && a < 0x02000000u && !(a & 3u); }

/* ---- camera: planes from the projection, cached on the words they come from ---- */
#define MC_NKEY 24   /* the whole projection matrix, then the eight view words */
static const uint32_t mc_key_addr[8] = { D_CX, D_CY, D_RX1, D_RX0, D_RY1, D_RY0, D_FAR, D_NEAR };
static inline uint32_t mc_key_word(int i) { return MC_W(i < 16 ? D_PROJ + 4u * (uint32_t)i : mc_key_addr[i - 16]); }
static struct {
    float nzn, nzf, xa, xb, ya, yb;   /* what mc_beyond reads, one cache line: -zn, -zf and the slopes */
    int ok;                      /* 1: planes valid */
    float zn, zf;                /* cull where z > -zn + r or z < -zf - r */
    float xac, xbc, yac, ybc;    /* side planes: nx = +-c, nz = c t; kept as t (slope: xa, xb, ya, yb) and c = 1 / sqrt(1 + t^2) */
    uint32_t key[MC_NKEY];
} mc_cam __attribute__((aligned(32))) = { .key = { 1, 0 } };

/* no libcalls on the SH-4: FSQRT directly (sqrtf would go through errno handling and the game's --wrap=sqrtf), and
 * sign / range tests on the bit patterns (GCC turns !(a > b) into an __unordsf2 call) */
#ifdef __sh__
static inline float mc_sqrt(float x) { __asm__("fsqrt %0" : "+f"(x)); return x; }
#else
static inline float mc_sqrt(float x) { return __builtin_sqrtf(x); }
#endif
static inline uint32_t mc_bits(float f) { union { float f; uint32_t u; } v; v.f = f; return v.u; }
static inline int mc_fin(float f) { return (mc_bits(f) & 0x7F800000u) != 0x7F800000u; }
static inline int mc_pos(float f) { return mc_bits(f) - 1u < 0x7F7FFFFFu; }          /* finite and > 0 */
static inline int mc_ge0(float f) { const uint32_t u = mc_bits(f); return u <= 0x7F7FFFFFu || u == 0x80000000u; }
static inline int mc_le0(float f) { const uint32_t u = mc_bits(f); return (u >> 31 && u <= 0xFF7FFFFFu) || u == 0; }
static inline int mc_zero(uint32_t a) { return (MC_W(a) << 1) == 0; }   /* +0 or -0 */

static __attribute__((noinline)) void mc_cam_build(void) {
    mc_cam.ok = 0;
    for (int i = 0; i < MC_NKEY; i++) mc_cam.key[i] = mc_key_word(i);
    /* func_00521160's form: m[0], m[5], m[10], m[14], m[11] = -1, everything else 0 */
    if (MC_W(D_PROJ + 0x2C) != 0xBF800000u) return;
    if (!(mc_zero(D_PROJ + 0x04) && mc_zero(D_PROJ + 0x08) && mc_zero(D_PROJ + 0x0C) && mc_zero(D_PROJ + 0x10) &&
          mc_zero(D_PROJ + 0x18) && mc_zero(D_PROJ + 0x1C) && mc_zero(D_PROJ + 0x20) && mc_zero(D_PROJ + 0x24) &&
          mc_zero(D_PROJ + 0x30) && mc_zero(D_PROJ + 0x34) && mc_zero(D_PROJ + 0x3C))) return;
    const float p00 = MC_F(D_PROJ), p11 = MC_F(D_PROJ + 0x14), p22 = MC_F(D_PROJ + 0x28), p32 = MC_F(D_PROJ + 0x38);
    const float cx = MC_F(D_CX), cy = MC_F(D_CY);
    const float x1 = MC_F(D_RX1), x0 = MC_F(D_RX0), y1 = MC_F(D_RY1), y0 = MC_F(D_RY0);
    float zn = MC_F(D_NEAR), zf = MC_F(D_FAR);
    if (!(mc_fin(p22) && mc_fin(p32))) return;
    if (!(mc_pos(p00) && mc_pos(p11) && mc_pos(cx) && mc_pos(cy) && mc_pos(zn) && mc_pos(zf))) return;
    if (mc_bits(zf) <= mc_bits(zn)) return;   /* both positive: the bit patterns order like the values */
    /* the rectangle must contain the view centre: every plane then has the eye on its inner side */
    if (!(mc_ge0(x1) && mc_le0(x0) && mc_ge0(y1) && mc_le0(y0))) return;
    /* near / far of the projection itself: m[10] = -n / (f - n), m[14] = -f n / (f - n) -> f = m14 / m10,
     * n = f m10 / (m10 - 1); the wider of the two ranges */
    if (p22 < 0.0f && p32 < 0.0f) {
        const float pf = p32 / p22, pn = pf * p22 / (p22 - 1.0f);
        if (mc_pos(pf) && mc_pos(pn) && mc_bits(pf) > mc_bits(pn)) {
            if (pn < zn) zn = pn;
            if (pf > zf) zf = pf;
        }
    }
    mc_cam.zn = zn; mc_cam.zf = zf; mc_cam.nzn = -zn; mc_cam.nzf = -zf;
    /* func_00528C40 (perspective): slope t = (edge / centre) / p; inside: (+-x + t z) / sqrt(1 + t^2) <= r */
    const float ipx = 1.0f / p00, ipy = 1.0f / p11;
    const float txa = ipx * (x1 / cx), txb = ipx * (x0 / -cx), tya = ipy * (y0 / -cy), tyb = ipy * (y1 / cy);
    if (!(mc_fin(txa) && mc_fin(txb) && mc_fin(tya) && mc_fin(tyb))) return;
    mc_cam.xa = txa; mc_cam.xac = 1.0f / mc_sqrt(1.0f + txa * txa);
    mc_cam.xb = txb; mc_cam.xbc = 1.0f / mc_sqrt(1.0f + txb * txb);
    mc_cam.ya = tya; mc_cam.yac = 1.0f / mc_sqrt(1.0f + tya * tya);
    mc_cam.yb = tyb; mc_cam.ybc = 1.0f / mc_sqrt(1.0f + tyb * tyb);
    mc_cam.ok = 1;
}

static __attribute__((noinline)) int mc_cam_look(void) {   /* mc_key_word(0..23), written out: 16 words in a row, then the words' own places */
    const uint32_t *k = mc_cam.key;
    const volatile uint32_t *p = (const volatile uint32_t *)(uintptr_t)D_PROJ;
    uint32_t d = 0;
    __asm__("" : "+r"(p));
    for (int i = 0; i < 4; i++) { d |= *k++ ^ *p++; d |= *k++ ^ *p++; d |= *k++ ^ *p++; d |= *k++ ^ *p++; }
    p += (D_NEAR - (D_PROJ + 0x40u)) / 4u;
#define MC_K(j, a) d |= k[j] ^ p[((int32_t)(a) - (int32_t)D_NEAR) / 4]
    MC_K(7, D_NEAR); MC_K(6, D_FAR); MC_K(2, D_RX1); MC_K(3, D_RX0); MC_K(4, D_RY1); MC_K(5, D_RY0);
    p -= (D_NEAR - D_CX) / 4u;
    d |= k[0] ^ p[0]; d |= k[1] ^ p[1];
#undef MC_K
    if (d) mc_cam_build();
    return mc_cam.ok && MC_W(D_ORTHO) != 1u;
}
/* These words are looked at once per object draw: inside one nothing sets a camera but, for all we know, a function the game has hung in (the material callback,
 * an environment function): behind one of those they are looked at again.  0: outside of an object draw, always looked at; 1: not looked at yet; 2 / 3: the answer */
static uint32_t mc_seen;
static inline int mc_cam_get(void) {
    const uint32_t s = mc_seen;
    if (s > 1) return (int)s - 2;
    const int v = mc_cam_look();
    if (s) mc_seen = 2u + (uint32_t)v;
    return v;
}
static inline void mc_cam_again(void) { if (mc_seen) mc_seen = 1; }
#define D_MATCB  0x00873D08u   /* gp-0x4268: material setup callback (0: 0x5246B0 / 0x52AF30) */

/* The frustum planes the image of the mesh set's sphere under m lies wholly outside of: bit 0 near, 1 far, 2..5 the
 * side planes; 0 = it reaches inside every one of them; MC_UNUSABLE = a value is not finite (keep). ms = mesh set,
 * m = its matrix to view space, q = mc_stretch(m). */
#define MC_UNUSABLE 0x40u
/* largest stretch of m: sigma^2 <= max row sum of |M^T M| */
static __attribute__((noinline)) float mc_stretch(uint32_t a) {
    const float *m = (const float *)(uintptr_t)a;
    const float m0 = *m++, m1 = *m++, m2 = *m; m += 2;
    const float m4 = *m++, m5 = *m++, m6 = *m; m += 2;
    const float m8 = *m++, m9 = *m++, m10 = *m;
    const float aa = m0 * m0 + m1 * m1 + m2 * m2, bb = m4 * m4 + m5 * m5 + m6 * m6, cc = m8 * m8 + m9 * m9 + m10 * m10;
    const float ab = __builtin_fabsf(m0 * m4 + m1 * m5 + m2 * m6), ac = __builtin_fabsf(m0 * m8 + m1 * m9 + m2 * m10),
                bc = __builtin_fabsf(m4 * m8 + m5 * m9 + m6 * m10);
    float s2 = aa + ab + ac;
    const float sb = bb + ab + bc, sc = cc + ac + bc;
    if (sb > s2) s2 = sb;
    if (sc > s2) s2 = sc;
    return mc_sqrt(s2);
}
static inline __attribute__((always_inline)) void mc_centre(uint32_t ms, uint32_t m, float *x, float *y, float *z) {
    const float *const c = (const float *)(uintptr_t)ms;
    dc_xfpoint((const float *)(uintptr_t)m, c[0], c[1], c[2], x, y, z);
}
/* 0: the centre itself is inside every plane (or not a number): mc_planes_at returns 0 or MC_UNUSABLE then, whatever the radius (r >= 0), so
 * neither the stretch nor the distances are needed */
static inline __attribute__((always_inline)) int mc_beyond(float x, float y, float z) {
    const float *c = &mc_cam.nzn;
#ifdef __sh__
    float a, b, d, e; int r;   /* the C form below; products side by side, ~17 cycles */
    __asm__ __volatile__(
        "fmov.s @%[c]+,%[a]\n fmov.s @%[c]+,%[b]\n"
        "fcmp/gt %[a],%[z]\n fmov.s @%[c]+,%[a]\n bt 9f\n"
        "fcmp/gt %[z],%[b]\n fmov.s @%[c]+,%[b]\n bt 9f\n"
        "fmov.s @%[c]+,%[d]\n fmul %[z],%[a]\n"
        "fmov.s @%[c],%[e]\n  fmul %[z],%[b]\n"
        "fmul %[z],%[d]\n     fmul %[z],%[e]\n"
        "fadd %[x],%[a]\n     fcmp/gt %[x],%[b]\n bt 9f\n"
        "fadd %[y],%[d]\n     fcmp/gt %[y],%[e]\n bt 9f\n"
        "fldi0 %[b]\n         fcmp/gt %[b],%[a]\n bt 9f\n"
        "fcmp/gt %[b],%[d]\n 9: movt %[r]"
        : [c] "+r"(c), [a] "=&f"(a), [b] "=&f"(b), [d] "=&f"(d), [e] "=&f"(e), [r] "=r"(r)
        : [x] "f"(x), [y] "f"(y), [z] "f"(z), "m"(mc_cam) : "t");
    return r;
#else
    return z > c[0] || c[1] > z || c[3] * z > x || c[5] * z > y || x + c[2] * z > 0.0f || y + c[4] * z > 0.0f;
#endif
}
static inline __attribute__((always_inline)) uint32_t mc_planes_at(float rad, float x, float y, float z, float q) {
    const float r = rad * q * MC_RAD_K + MC_ABS_K * (__builtin_fabsf(x) + __builtin_fabsf(y) + __builtin_fabsf(z));
    if (!(mc_fin(r) && mc_fin(x) && mc_fin(y) && mc_fin(z))) return MC_UNUSABLE;
    uint32_t k = 0;
    if (z > r - mc_cam.zn) k |= 1u;
    if (z < -mc_cam.zf - r) k |= 2u;
    if ((x + mc_cam.xa * z) * mc_cam.xac > r) k |= 4u;
    if ((mc_cam.xb * z - x) * mc_cam.xbc > r) k |= 8u;
    if ((y + mc_cam.ya * z) * mc_cam.yac > r) k |= 16u;
    if ((mc_cam.yb * z - y) * mc_cam.ybc > r) k |= 32u;
    return k;
}
static inline __attribute__((always_inline)) uint32_t mc_planes(uint32_t ms, uint32_t m, float q) {
    float x, y, z;
    mc_centre(ms, m, &x, &y, &z);
    return mc_planes_at(MC_F(ms + 0xC), x, y, z, q);
}
/* The box of a mesh set whose sphere (centre at x y z in view space) reaches inside every plane: 1 or 4 (mc_planes_at's bits) when it lies wholly behind the near plane or outside
 * a side plane, else 0.  w: the vertex list's word at + 0x10, 1 << 30 | hz << 20 | hy << 10 | hx, each h a half size in 1/1000 of the radius, rounded up; 0 (as in every rigid list
 * on the PS2 disc): no box.  Along a plane's normal the box reaches as far as its three half edges' parts together.  A box outside a plane has its centre outside
 * too, so this is asked for sets that mc_beyond picks only, and only of the planes the centre is beyond. */
static __attribute__((noinline)) uint32_t mc_box(uint32_t ms, uint32_t a, uint32_t w, float x, float y, float z) {
    if (w >> 30 != 1u) return 0;
    const float *const m = (const float *)(uintptr_t)a;
    const float s = MC_F(ms + 0xC) * (1.001f / 1000.0f);   /* (0.1 %: the products' rounding) */
    const float hx = s * (float)(int32_t)(w & 0x3FFu), hy = s * (float)(int32_t)(w >> 10 & 0x3FFu), hz = s * (float)(int32_t)(w >> 20 & 0x3FFu);
    const float zx = m[2] * hx, zy = m[6] * hy, zz = m[10] * hz, e = MC_ABS_K * (__builtin_fabsf(x) + __builtin_fabsf(y) + __builtin_fabsf(z));
    if (z + mc_cam.zn > __builtin_fabsf(zx) + __builtin_fabsf(zy) + __builtin_fabsf(zz) + e) return 1;
#define MC_SIDE(c, t, sg) do { const float d_ = (t) * z sg (c); \
        if (d_ > 0.0f && d_ > __builtin_fabsf((t) * zx sg c##x) + __builtin_fabsf((t) * zy sg c##y) + __builtin_fabsf((t) * zz sg c##z) + e * (1.0f + __builtin_fabsf(t))) return 4; } while (0)
    const float xx = m[0] * hx, xy = m[4] * hy, xz = m[8] * hz;
    MC_SIDE(x, mc_cam.xa, +); MC_SIDE(x, mc_cam.xb, -);
    const float yx = m[1] * hx, yy = m[5] * hy, yz = m[9] * hz;
    MC_SIDE(y, mc_cam.ya, +); MC_SIDE(y, mc_cam.yb, -);
#undef MC_SIDE
    return 0;
}
static inline int mc_code(uint32_t k) { return (k & 1u) ? 1 : (k & 2u) ? 2 : 3; }

/* 0 keep; 1 behind the near plane, 2 beyond far, 3 outside a side plane; -1 no usable camera (keep).
 * ms = mesh set, m = its matrix to view space */
int dc_meshcull_test(uint32_t ms, uint32_t m) {
    if (!mc_cam_get()) return -1;
    if (!mc_pos(MC_F(ms + 0xC))) return 0;
    const uint32_t k = mc_planes(ms, m, mc_stretch(m));
    return k && k != MC_UNUSABLE ? mc_code(k) : 0;
}
#ifndef __sh__
int dc_meshcull_box(uint32_t ms, uint32_t m, uint32_t w) {   /* host test: mc_box by itself */
    float x, y, z;
    if (!mc_cam_get()) return -1;
    mc_centre(ms, m, &x, &y, &z);
    return (int)mc_box(ms, m, w, x, y, z);
}
#endif

/* Skinned mesh set: ms = mesh set (bind-pose sphere), pal = the matrix palette of the draw (0x40 per matrix, to view
 * space), mtxpal / nmtx = the vertex list's palette index list, npal = the object's palette size (obj + 0x34).
 * func_00522E50 uploads palette[mtxpal[i]] as bone i (VU qwords 0x180 + 4 i) for i < nmtx; every vertex is
 * A (pos, 1) or A (pos, 1) (1 - w) + B (pos, 1) w with A, B among those bones and w in [0, 1], pos inside the sphere
 * (disc: tests/asm_c/meshcull_skin.py). So the vertex lies in the convex hull of the sphere's images under the nmtx
 * bones: when ONE frustum plane has every image wholly outside, every vertex is outside it. Return as
 * dc_meshcull_test. Keep: a bone count outside 1..28 (the upload area ends at 0x1F0), a palette index outside the
 * palette, a matrix that is not finite. */
#define MC_SKIN_MAXB 28u
int dc_meshcull_skin_test(uint32_t ms, uint32_t pal, uint32_t mtxpal, uint32_t nmtx, uint32_t npal) {
    if (!mc_cam_get()) return -1;
    if (!mc_pos(MC_F(ms + 0xC))) return 0;
    if (nmtx - 1u >= MC_SKIN_MAXB) return 0;
    uint32_t k = 0x3Fu;
    for (uint32_t i = 0; i < nmtx; i++) {
        const uint32_t b = MC_W(mtxpal + 4u * i);
        if (b >= npal) return 0;
        k &= mc_planes(ms, pal + (b << 6), mc_stretch(pal + (b << 6)));   /* MC_UNUSABLE clears every plane */
        if (!k) return 0;
    }
    return mc_code(k);
}

/* ---- the loops ---- */
static struct mc_ctx { uint32_t obj, sub, mtx, pal; } mc;   /* sub != 0: inside a wrapped loop; pal: mtx is a palette */

/* the wrapped loop running: 3 = 0x533680, 4 = 0x5233A0, 5 = 0x52C2E0 */
static uint32_t mc_kind;

/* the per-instance status call of func_00533680, for an instance whose node is visible: 1 = cull this set of it */
static int mc_decide(void) {
    const uint32_t sub = mc.sub, obj = mc.obj, idx = MC_W(D_MSIDX), mtx = MC_W(D_IMTX);
    if (mtx < 0x00100000u || mtx >= 0x02000000u || (mtx & 3u)) { dc_meshcull_st.nomatch++; return 0; }
    if (MC_W(D_OBJ) != obj || idx >= MC_W(sub + 4) || MC_W(obj + 0x3C) + MC_W(D_SUBIDX) * 0x14u != sub) { dc_meshcull_st.nomatch++; return 0; }
    const uint32_t ms = MC_W(sub + 8) + idx * 0x24u;
    if (MC_W(ms + 0x10) != MC_W(D_NODE)) { dc_meshcull_st.nomatch++; return 0; }
    const uint32_t vi = MC_W(ms + 0x1C);
    if (vi >= MC_W(obj + 0x18)) { dc_meshcull_st.nomatch++; return 0; }
    if (MC_W(MC_W(obj + 0x1C) + vi * 8u) & 0x00FF0000u) return 0;   /* primitive-list vertices: func_0052F940 */
    const int r = dc_meshcull_test(ms, mtx);
    if (r < 0) { dc_meshcull_st.nocam++; return 0; }
    dc_meshcull_st.tested++;
    if (r == 1) dc_meshcull_st.cull_near++;
    else if (r == 2) dc_meshcull_st.cull_far++;
    else if (r == 3) dc_meshcull_st.cull_side++;
    return r > 0;
}

/* weak: without the GAME_WRAPS line this file links and stays inert (the "meshcull:" line then shows 0 tested) */
uint32_t __real_func_00533220(uint32_t st) __attribute__((weak));
uint32_t __real_func_005233A0(MC_ARGS) __attribute__((weak));
uint32_t __real_func_0052C2E0(MC_ARGS) __attribute__((weak));

/* MC_PAL: the palette matrix whose light matrix (VU 0x3F8) and product with the projection (VU 0x1FC) are in VU memory, from the draw set-up
 * (material index -1) or a skinned sub-object (its bones) on. Mesh sets of one node follow each other: those two products, the normal matrix and both packets are
 * made once for them, as the one-matrix loops do for a whole object. Nothing else in these loops writes 0x1FC but func_0052C140; a
 * material that writes 0x3F8 asks for the reload (D_LIGHT). */
static struct { uint32_t mvp, light, obj, mtx, how; } mc_pal;

#define MC_LOOP(name, kind_, pal_) \
uint32_t __wrap_##name(MC_ARGS) { \
    const struct mc_ctx prev = mc; const uint32_t pk = mc_kind; \
    mc.obj = a0; mc.sub = a1; mc.mtx = a2; mc.pal = pal_; mc_kind = kind_; \
    const uint32_t v = __real_##name(MC_PASS); \
    mc = prev; mc_kind = pk; mc_pal.obj = 0; \
    return v; \
}
/* Instanced: func_00533680 (obj, subobj, matrices, node status lists, count, mode) from func_005339B0 draws every mesh
 * set once per instance: per set the reset 0x523900 (result not read: it passes through here, kind 3) and the
 * material, then per instance the matrix (-> D_0089C898), the instance's node status and func_00533220 (status):
 * non-zero skips that instance of the set (before its matrix upload and packet). The cull is per (mesh set,
 * instance): the mesh set's sphere through the instance's matrix; a culled pair gets func_00533220 with status | 1,
 * which returns 1 and writes nothing. */
/* (the loop itself: mc_inst, below) */
MC_LOOP(func_005233A0, 4, 1)   /* skinned sub-objects of func_005239A0 */
MC_LOOP(func_0052C2E0, 5, 1)   /* skinned sub-objects of func_0052CA90 */

uint32_t __wrap_func_00533220(uint32_t st) {
    if (mc_kind == 3 && !(st & 1u) && mc_decide()) st |= 1u;
    return __real_func_00533220(st);
}
/* ---- skinned mesh sets: func_005233A0 / func_0052C2E0 (obj, subobj, matrix palette, node status) ----
 * Per mesh set both loops run: reset (0x523900 / 0x52BEB0; non-zero skips), draw state words, material setup
 * (func_00522D50 / func_00522D90 with a0 = 0x89C870; ZERO SKIPS THE MESH SET: the game's own path), then
 *   D_0089C934 |= D_0089C938; if (D_0089C698) light matrix reload 0x523300 / 0x52BAA0 (0x768BF0);
 *   environment matrix upload by D_0089C938 & 0x1F; the draw leaf: 0x52F570 (primitive-list vertices) or
 *   func_00522F20 / func_0052CD10 (vertex-list entry D_0089C890, palette).
 * The leaf uploads the bones (0x522E50), selects the program by key = D_0089C934 | (flags & 0x70) << 1 | (flags & 3)
 * << 11 (| 0x2000 with D_0089C900 && D_0089C940; cached in D_0089C954), appends MSCAL 0 (0x5371F0) and the REF to
 * the packet (0x537220): display-list entries only, nothing a later draw reads (the next leaf uploads its own bones
 * and compares its key with the cache, which then still names the program loaded).
 * The cull cannot sit at the reset: the render state comes from the material (0x10000 = the silhouette programs,
 * which push vertices along the light direction, out of the bones' hull). So it sits at the return of the material
 * setup, where the state is final: a culled mesh set gets the light reload the loop would do and then the material's
 * "skip" result 0, i.e. everything of the iteration runs except the leaf.
 * Culled only when all of this holds (else the original result is returned unchanged):
 *   - the loop state matches (object, sub-object with type bit 0x200, index, node, vertex-list entry), no repeat pass;
 *   - vertex list without primitive list, flags exactly 0x11 (2-bone) or 0x31 (1-bone): the lit programs 51e3322a /
 *     3c86d23c (docs/VU1.md), whose position is MVP x blend(bone x pos) with MVP = the projection D_0089C6E0 (uploaded
 *     by the loop: 0x536A60 slot 1). 0x12 / 0x32 (15 sets on the disc, other programs) are not culled;
 *   - render state D_0089C934 | D_0089C938 0, 1, 3 (a second layer over the same positions: 82b9cf29 / dc3bcfb6, 404d6534 /
 *     4428160b) or, with one bone, 0x10 (environment map: b434991b), and no 0x2000; for 1, 3 and 0x10 the wrap does the |=
 *     and the environment upload of the loop too, so only the leaf is left out; in 0x52C2E0 also D_0089C924 & 0xFE == 0 (0x52CD10's other programs and its
 *     0x529FC0 draw);
 *   - dc_meshcull_skin_test: one plane with the sphere outside under every bone of the vertex list. */
#define D_VENT   0x0089C890u   /* loop state: vertex-list entry of the mesh set */
#define D_RSTATE 0x0089C934u   /* render state (reset per mesh set) */
#define D_MSTATE 0x0089C938u   /* the material's render state bits */
#define D_LIGHT  0x0089C698u   /* light matrix reload pending */
#define D_LIGHTM 0x00768BF0u
#define D_ENVM   0x00873C90u   /* the environment matrix (gp - 0x42E0) */
struct dc_meshcull_skin_stats { uint32_t seen, tested, cull_near, cull_far, cull_side, state, fmt, nocam, nomatch, repeat; } dc_meshcull_skin;
static int mc_skin_decide(void) {
    struct dc_meshcull_skin_stats *k = &dc_meshcull_skin;
    const uint32_t sub = mc.sub, obj = mc.obj, idx = MC_W(D_MSIDX);
    k->seen++;
    if (MC_W(D_REPEAT)) { k->repeat++; return 0; }
    if (MC_W(D_OBJ) != obj || !(MC_W(sub) & 0x200u) || idx >= MC_W(sub + 4) ||
        MC_W(obj + 0x3C) + MC_W(D_SUBIDX) * 0x14u != sub) { k->nomatch++; return 0; }
    const uint32_t ms = MC_W(sub + 8) + idx * 0x24u;
    const uint32_t vi = MC_W(ms + 0x1C);
    if (MC_W(ms + 0x10) != MC_W(D_NODE) || vi >= MC_W(obj + 0x18)) { k->nomatch++; return 0; }
    const uint32_t ve = MC_W(obj + 0x1C) + vi * 8u;
    if (MC_W(D_VENT) != ve) { k->nomatch++; return 0; }
    if (MC_W(ve) & 0x00FF0000u) { k->fmt++; return 0; }
    const uint32_t p = MC_W(ve + 4);
    if (!mc_ptr(p)) { k->nomatch++; return 0; }
    const uint32_t fl = MC_W(p);
    if (fl != 0x11u && fl != 0x31u) { k->fmt++; return 0; }
    const uint32_t rs = MC_W(D_RSTATE) | MC_W(D_MSTATE);
    if (rs && rs != 1u && rs != 3u && !(rs == 0x10u && fl == 0x31u)) { k->state++; return 0; }
    if (MC_W(0x0089C900u) && MC_W(0x0089C940u)) { k->state++; return 0; }
    if (mc_kind == 5 && (MC_W(0x0089C924u) & 0xFEu)) { k->state++; return 0; }
    const uint32_t mp = MC_W(p + 0x10);
    if (!mc_ptr(mp)) { k->nomatch++; return 0; }
    const int r = dc_meshcull_skin_test(ms, mc.mtx, mp, MC_W(p + 0xC), MC_W(obj + 0x34));
    if (r < 0) { k->nocam++; return 0; }
    k->tested++;
    if (r == 1) k->cull_near++;
    else if (r == 2) k->cull_far++;
    else if (r == 3) k->cull_side++;
    return r > 0;
}
uint32_t __real_func_00522D50(MC_ARGS) __attribute__((weak));
uint32_t __real_func_00522D90(MC_ARGS) __attribute__((weak));
uint32_t func_00523300(uint32_t), func_0052BAA0(uint32_t), func_00536A60(uint32_t, uint32_t);
/* what both loops do after the light reload and before the leaf, for the states mc_skin_decide lets through */
static void mc_skin_env(void) {
    const uint32_t m = MC_W(D_MSTATE) & 0x1Fu;
    MC_W(D_RSTATE) |= MC_W(D_MSTATE);
    if (m == 3u) func_00536A60(3, MC_W(D_ENVM));
    else if (m == 0x10u) func_00536A60(2, MC_W(D_ENVM));
}
uint32_t __wrap_func_00522D50(MC_ARGS) {
    const uint32_t v = __real_func_00522D50(MC_PASS);
    if (MC_W(D_MATCB)) mc_cam_again();
    if (v && mc_kind == 4 && mc_skin_decide()) {
        if (MC_W(D_LIGHT)) func_00523300(D_LIGHTM);
        mc_skin_env();
        return 0;
    }
    return v;
}
uint32_t __wrap_func_00522D90(MC_ARGS) {
    const uint32_t v = __real_func_00522D90(MC_PASS);
    if (MC_W(D_MATCB)) mc_cam_again();
    if (v && mc_kind == 5 && mc_skin_decide()) {
        if (MC_W(D_LIGHT)) func_0052BAA0(D_LIGHTM);
        mc_skin_env();
        return 0;
    }
    return v;
}

/* ---- the rigid mesh-set loops, native: func_005327C0 / 0x523640 (reset 0x523900), 0x532C40 / 0x52C660 (reset 0x52BEB0) ----
 * mc_next (mc_walk) finds the next mesh set that is drawn; a hidden or culled one costs its status word and one sphere test and
 * leaves nothing behind: the original writes its index, its node and (0x52BEB0 only) the reset's fixed words, which the
 * next drawn set writes again; mc_loop writes them once when the list ends on such a set. mc_draw is one iteration of
 * the translation for a drawn set: same callees, same arguments (except registers no callee reads), same memory. */
#define MC_PAL   1u   /* the matrix is palette[mesh set + 0x14] and its products are made per mesh set */
#define MC_FLAGS 2u   /* 0x532C40 / 0x52C660: the draws with flags */
#define MC_CULL  4u   /* the camera is usable and the loop state is the enclosing draw's */
/* the draw state's words at 0x89C800 + o, o a constant, by two base registers: an address constant for each was a literal to load */
#define D_(o)    (*((o) < 0xB0 ? dw_ + ((int)(o) - 0x70) / 4 : dx_ + ((int)(o) - 0x100) / 4))
#define MC_D     volatile uint32_t *dw_ = (volatile uint32_t *)(uintptr_t)0x0089C870u, *dx_ = (volatile uint32_t *)(uintptr_t)0x0089C900u; \
                 __asm__("" : "+r"(dw_)); __asm__("" : "+r"(dx_))
#define MC_DX    volatile uint32_t *const dw_ = 0, *dx_ = (volatile uint32_t *)(uintptr_t)0x0089C900u; __asm__("" : "+r"(dx_)); (void)dw_

/* the parts of a small object (dc_nncull.c "Small objects"): from the distance mc_part x radius on, and never nearer than MC_SEEN (NC_SEEN), a set is too small to see */
extern float dc_nncull_part(void) __attribute__((weak));   /* (not in the host test) */
static float mc_part;                                      /* the object's being drawn; 0: every set is drawn */
#define MC_SEEN 116.0f
static __attribute__((noinline)) int mc_tiny(uint32_t ms, uint32_t m, float x, float y, float z) {
    const float d2 = x * x + y * y + z * z, r = MC_F(ms + 0xC) * mc_stretch(m) * mc_part;
    return d2 > MC_SEEN * MC_SEEN && d2 > r * r;
}
/* first mesh set >= k of the sub-object that is neither hidden by its node nor culled; n when none is left */
static __attribute__((noinline)) uint32_t mc_walk(uint32_t obj, uint32_t sub, uint32_t mtx, uint32_t nst, uint32_t how, uint32_t k) {
    const uint32_t n = MC_W(sub + 4);
    uint32_t ms = MC_W(sub + 8) + k * 0x24u, m = mtx, last = 0;
    float q = 0.0f, x, y, z;
    for (; (int32_t)k < (int32_t)n; k++, ms += 0x24u) {
        if (nst && (MC_W(nst + (MC_W(ms + 0x10) << 2)) & 1u)) continue;
        if (dc_hid_set(MC_W(ms + 0x1C))) continue;                          /* behind the course from here (dc_hidden.c) */
        if (!(how & MC_CULL) || !mc_pos(MC_F(ms + 0xC))) return k;
        if (how & MC_PAL) m = mtx + (MC_W(ms + 0x14) << 6);
        mc_centre(ms, m, &x, &y, &z);
        DC_STAT(dc_meshcull_st.tested++);
        if (__builtin_expect(mc_part > 0.0f, 0) && mc_tiny(ms, m, x, y, z)) continue;
        if (!mc_beyond(x, y, z)) return k;
        if (m != last) { last = m; q = mc_stretch(m); }
        uint32_t p = mc_planes_at(MC_F(ms + 0xC), x, y, z, q);
        if (p == MC_UNUSABLE) return k;
        const uint32_t vi = MC_W(ms + 0x1C), ve = MC_W(obj + 0x1C) + vi * 8u;
        if (vi >= MC_W(obj + 0x18) || (MC_W(ve) & 0x00FF0000u)) return k;   /* primitive-list vertices (func_0052F940) are always drawn */
        if (!p && !(p = mc_box(ms, m, MC_W(MC_W(ve + 4) + 0x10), x, y, z))) return k;
        DC_STAT(if (p & 1u) dc_meshcull_st.cull_near++;
        else if (p & 2u) dc_meshcull_st.cull_far++;
        else dc_meshcull_st.cull_side++);
    }
    return k;
}

/* the same; set k itself, mostly drawn, is looked at in place */
static inline __attribute__((always_inline)) uint32_t mc_next(uint32_t obj, uint32_t sub, uint32_t mtx, uint32_t nst, uint32_t how, uint32_t k) {
    const uint32_t ms = MC_W(sub + 8) + k * 0x24u;
    if ((how & MC_CULL) && (int32_t)k < (int32_t)MC_W(sub + 4) && !(nst && (MC_W(nst + (MC_W(ms + 0x10) << 2)) & 1u)) && !dc_hid_set(MC_W(ms + 0x1C))) {
        float x, y, z;
        mc_centre(ms, how & MC_PAL ? mtx + (MC_W(ms + 0x14) << 6) : mtx, &x, &y, &z);
        if (!(mc_part > 0.0f) && !mc_beyond(x, y, z)) { DC_STAT(if (mc_pos(MC_F(ms + 0xC))) dc_meshcull_st.tested++); return k; }
    }
    return mc_walk(obj, sub, mtx, nst, how, k);
}

/* func_00523900 (st, fl) for st bit 0 clear */
static inline void mc_reset_a(uint32_t st, uint32_t fl) {
    MC_DX;
    D_(0xF0) = 0; D_(0x114) = 0;
    D_(0x100) = st & 0x22u ? 1u : D_(0xC0);
    D_(0x11C) = 0; D_(0x108) = 0; D_(0x134) = 0;
    if (fl & 2u) { D_(0x120) = 1; D_(0x130) = 0x40; } else { D_(0x120) = 0; D_(0x130) = 0; }
}
/* func_0052BEB0 (st, fl) */
static __attribute__((noinline)) void mc_reset_b(uint32_t st, uint32_t fl) {
    MC_DX;
#ifdef __sh__   /* the words 0xB0..0xE4 but 0xC8, 0xCC, each to + 0x40: six pairs */
    uint32_t s = 0x0089C800u + 0xB0u;
    __asm__ __volatile__(
        "fschg\n fmov @%0+,dr0\n fmov @%0+,dr2\n fmov @%0+,dr4\n add #8,%0\n fmov @%0+,dr6\n fmov @%0+,dr8\n fmov @%0+,dr10\n add #64,%0\n"
        "fmov dr10,@-%0\n fmov dr8,@-%0\n fmov dr6,@-%0\n add #-8,%0\n fmov dr4,@-%0\n fmov dr2,@-%0\n fmov dr0,@-%0\n fschg"
        : "+r"(s) : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "memory");
#else
    for (uint32_t o = 0xB0; o <= 0xE4; o += 4) if (o != 0xC8 && o != 0xCC) MC_W(0x0089C840u + o) = MC_W(0x0089C800u + o);
#endif
    D_(0x108) = 0; D_(0x134) = 0;
    if (st & 1u) return;
    if (st & 0x400u) {
        D_(0x124) = 1;
        if (!MC_W(0x00873E88u)) {
            D_(0x118) = 1; D_(0x114) = 1;
            if (*(volatile uint8_t *)(uintptr_t)0x00873E87u != 0x80) D_(0x120) = 1;
        }
    }
    if (st & 0x22u) D_(0x100) = 1;
    if (fl & 2u) D_(0x120) = 1;
    const uint32_t m = D_(0x124), v = (m & 2u ? 0x8000u : 0u) | (m & 1u ? 0x4000u : 0u);
    if (v) D_(0x134) = v;
    D_(0x130) = D_(0x120) ? 0x40u : 0u;
}

typedef uint32_t (*mc_fn)(MC_ARGS);
#include "dc_mat4.h"
#include "dc_gspacket.h"
uint32_t func_00516560(uint32_t ms, uint32_t m, float r);
uint32_t func_0052C270(uint32_t ms, uint32_t m);
uint32_t func_0052C090(void);
uint32_t func_00536420(uint32_t);
uint32_t func_0052C140(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_005246B0(MC_ARGS), func_0052AF30(MC_ARGS), func_00522D50(MC_ARGS), func_00522D90(MC_ARGS);
uint32_t dc_gp_mvp(uint32_t, uint32_t), dc_gp_reg0(uint32_t);   /* dc_gspacket.c */
uint32_t func_0051E640(uint32_t, uint32_t);
uint32_t func_0052F940(uint32_t, uint32_t);
uint32_t func_00523060(uint32_t), func_0052CF60(uint32_t);
void *mips_resolve_w(uint32_t, uint32_t, uint32_t, uint32_t);
#define D_ENVFN  0x00872884u   /* gp-0x56EC: environment matrix function */
#define MC_BUF(b) ((uint32_t)(uintptr_t)(b))
#ifdef __sh__
#define MC_AUTO
#else
#define MC_AUTO static   /* host test: an address below 4 GB */
#endif
#define MC_CALL2(f, a, b) ((mc_fn)(f))(a, b, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f)
#define MC_CALL1(f, a) (f)(a, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f)

/* the light matrix and the matrix of a set, sent where they are not there yet; m: its matrix */
static __attribute__((noinline)) void mc_consts(uint32_t m, uint32_t how) {
    MC_AUTO uint32_t buf[16] __attribute__((aligned(16)));
    if (how & MC_PAL ? !MC_W(0x0089C914u) && (mc_pal.light != m || MC_W(D_LIGHT)) : MC_W(D_LIGHT) != 0) {
        mc_pal.light = m;
        uint32_t l = how & MC_FLAGS ? 0x0089EDD0u : 0x0089ED90u;
        if (how & MC_PAL) { l = MC_BUF(buf); dc_mat4_x(l, 0x00768BF0u, m); }
        if (how & MC_FLAGS) func_0052BAA0(l); else func_00523300(l);
    }
    if ((how & MC_PAL) && mc_pal.mvp != m) { dc_gp_mvp(D_PROJ, m); mc_pal.mvp = m; }
}
/* A set like the last drawn one but for its texture, its vertices and perhaps its matrix (dc_nnmat.c): neither the reset nor the material and its constants are made again, every word of
 * the draw state they write is as they would leave it.  m: the last drawn set's material block, 0: it was not drawn the ordinary way (an environment
 * map, two layers, a mode, a callback, a test of the draw's own, a primitive list, drawn again, the same material as before); fl: its vertex list's flags for the program */
extern uint32_t dc_nm_alike(uint32_t, uint32_t, uint32_t) __attribute__((weak));   /* (not in the host test) */
extern uint32_t dc_nm_texture(uint32_t, uint32_t) __attribute__((weak));
extern uint32_t dc_gp_kick_next(uint32_t, uint32_t) __attribute__((weak));
static struct { uint32_t m, fl, st, mx; } mc_run;
#define MC_VF 0xBu   /* gp_kick's bits */
static __attribute__((noinline)) uint32_t mc_again(uint32_t obj, uint32_t ms, uint32_t mtx, uint32_t how) {
    const uint32_t mi = MC_W(ms + 0x18), vi = MC_W(ms + 0x1C), e = MC_W(obj + 0x14) + (mi << 3), ve = MC_W(obj + 0x1C) + (vi << 3);
    if (((MC_W(e) & 0xC00u) ^ 0x400u) | (MC_W(ve) & 0x00FF0000u)) return 0;
    const uint32_t q = MC_W(e + 4);
    /* the same material: 0x52AF30 / 0x5246B0 leave at once, and the switches it would set (0x89C8F0, 914, 91C, 920) stay as the reset has them */
    if (mi == MC_W(0x0089C870u) && ((MC_W(q + 0x40) & 0x1000009u) | (MC_W(q + 0x44) & 0x40u))) return 0;
    MC_D;
    if (((MC_W(MC_W(ve + 4)) & MC_VF) ^ mc_run.fl) || !dc_nm_alike(mc_run.m, q, (mc_run.fl & 3u) == 2 && !(D_(0x134) & ~0x2700u))) return 0;   /* (the programs of 0x76A2B0 / 0x76AF30) */
    D_(0x74) = D_(0x70); D_(0x7C) = D_(0x78);
    D_(0x70) = mi; D_(0x8C) = e; D_(0x78) = vi; D_(0x90) = ve;
    uint32_t only = GP_CALL_NEXT;
    if (q != mc_run.m) { mc_run.m = q; if (!dc_nm_texture(q, how & MC_FLAGS)) only = 0; }
    if ((how & MC_PAL) && MC_W(ms + 0x14) != mc_run.mx) {             /* another node: its matrix too */
        mc_run.mx = MC_W(ms + 0x14); mc_consts(mtx + (mc_run.mx << 6), how); only <<= 1;
    }
    dc_gp_kick_next(ve, only);
    return 1;
}
/* the rest of an iteration behind the reset; returns the v0 the translation leaves */
static __attribute__((noinline)) uint32_t mc_draw(uint32_t obj, uint32_t ms, uint32_t mtx, uint32_t how) {
    MC_D;
    const uint32_t m = how & MC_PAL ? mtx + (MC_W(ms + 0x14) << 6) : mtx;
    if ((how & MC_FLAGS) && D_(0x104) && !D_(0x100)) {   /* the draw's own mesh-set test (flag 0x10) */
        if (how & MC_PAL) {
            const uint32_t v = func_00516560(ms, m, MC_F(ms + 0xC));
            if (v == 0x20 || v == 0x22) D_(0x100) = 1;
            else if (v == 4) D_(0x108) = 1;
            else if (v == 0x10) return v;
        } else {
            const uint32_t v = func_0052C270(ms, m);
            if ((int32_t)v < 0) return v;
        }
    }
    D_(0x74) = D_(0x70);
    const uint32_t mi = MC_W(ms + 0x18), vi = MC_W(ms + 0x1C);
    D_(0x7C) = D_(0x78);
    D_(0x70) = mi; D_(0x8C) = MC_W(obj + 0x14) + (mi << 3);
    D_(0x78) = vi; D_(0x90) = MC_W(obj + 0x1C) + (vi << 3);
    if ((how & MC_FLAGS) && (D_(0x124) & 2u)) {
        if (how & MC_PAL) {                              /* func_0052C090, inlined there */
            const uint32_t w = D_(0xF4) ? 2u : D_(0xF0) ? 0u : 1u;
            if (D_(0x158) != w) { func_00536420(w); D_(0x158) = w; }
            mc_pal.mvp = mc_pal.light = 0;
        } else func_0052C090();
        return func_0052C140(D_(0x90), MC_W(obj + 0x24) + (MC_W(ms + 0x20) << 3), mtx, how & MC_PAL ? MC_W(ms + 0x14) : 0);
    }
    D_(0xA8) = 0;
    const mc_fn mat = how & MC_FLAGS ? (MC_W(D_MATCB) ? func_00522D90 : func_0052AF30) : (MC_W(D_MATCB) ? func_00522D50 : func_005246B0);
    if (!MC_CALL1(mat, 0x0089C870u)) return 0;
    D_(0x134) = D_(0x134) | D_(0x138);
    mc_consts(m, how);
    switch (D_(0x138) & 0x1Fu) {
    case 2: func_0051E640(m, 3); break;
    case 8: func_0051E640(m, 2); break;
    case 3: MC_CALL2(mips_resolve_w(MC_W(D_ENVFN), 0, 0, 0), m, 3); mc_cam_again(); break;
    case 0x10: MC_CALL2(mips_resolve_w(MC_W(D_ENVFN), 0, 0, 0), m, 2); mc_cam_again(); break;
    default: break;
    }
    const uint32_t ve = D_(0x90);
    if (dc_nm_alike && !((D_(0x138) & 0x1Fu) | (D_(0xA4) & 0x1FF00000u) | MC_W(D_MATCB) | MC_W(D_REPEAT) | ((MC_W(D_(0x8C)) & 0xC00u) ^ 0x400u) | (MC_W(ve) & 0x00FF0000u))
        && D_(0x70) != D_(0x74)   /* (else the material was not made: what is set belongs to the set before, perhaps of another node) */
        && !((how & MC_FLAGS) && (D_(0x104) | D_(0x124)))) {
        mc_run.m = MC_W(D_(0x8C) + 4); mc_run.fl = MC_W(MC_W(ve + 4)) & MC_VF; mc_run.mx = MC_W(ms + 0x14);
    }
    if (MC_W(ve) & 0x00FF0000u) return func_0052F940(ve, MC_W(obj + 0x24) + (MC_W(ms + 0x20) << 3));
    return how & MC_FLAGS ? func_0052CF60(ve) : func_00523060(ve);
}

/* the whole-object test below walked the same sets with the same matrix: the first one it kept */
static struct { uint32_t sub, k, how; } mc_first;

static __attribute__((noinline)) uint32_t mc_loop(uint32_t obj, uint32_t sub, uint32_t mtx, uint32_t nst, uint32_t how) {
    const uint32_t n = MC_W(sub + 4), sets = MC_W(sub + 8), fl = MC_W(sub), first = mc_first.sub;
    uint32_t k = 0, v = 0;
    if (!(how & MC_FLAGS)) MC_W(D_REPEAT) = 0;
    MC_W(D_MSIDX) = 0;
    if ((int32_t)n <= 0) return 0;
    if (MC_W(0x0089C870u) == 0xFFFFFFFFu || mc_pal.obj != obj || mc_pal.mtx != mtx || mc_pal.how != (how & (MC_PAL | MC_FLAGS))) {
        mc_pal.mvp = mc_pal.light = 0; mc_pal.obj = obj; mc_pal.mtx = mtx; mc_pal.how = how;
    }
    uint32_t known = MC_W(D_REPEAT);   /* set k is drawn without a test: again (repeat pass), or it has passed already */
    if (first && !known) {
        if (sub < first) { k = n; how |= MC_CULL; }   /* no test left to run */
        else if (sub == first) { k = mc_first.k; known = 1; mc_first.sub = 0; how |= mc_first.how; }
    }
    if (!(how & MC_CULL) && MC_W(D_OBJ) == obj && MC_W(obj + 0x3C) + MC_W(D_SUBIDX) * 0x14u == sub && mc_cam_get()) how |= MC_CULL;
    while (k < n) {
        if (!known) k = mc_next(obj, sub, mtx, nst, how, k);
        if (k >= n) break;
        const uint32_t ms = sets + k * 0x24u, nd = MC_W(ms + 0x10);
        const uint32_t st = nst ? MC_W(nst + (nd << 2)) : 0;
        __builtin_prefetch((const void *)(uintptr_t)(MC_W(obj + 0x14) + (MC_W(ms + 0x18) << 3)));   /* mc_draw's material and vertex entries */
        __builtin_prefetch((const void *)(uintptr_t)(MC_W(obj + 0x1C) + (MC_W(ms + 0x1C) << 3)));
        MC_W(D_MSIDX) = k; MC_W(D_NODE) = nd;
        if (mc_run.m && mc_run.st == st && !known && mc_again(obj, ms, mtx, how)) {
            v = 0; k++;
            MC_W(D_MSIDX) = k;
            if (k >= n) { mc_run.m = 0; return v; }
            continue;
        }
        mc_run.m = 0; mc_run.st = st;
        __builtin_prefetch((const void *)(uintptr_t)(ms + 0x24)); __builtin_prefetch((const void *)(uintptr_t)(ms + 0x24 + 0x20));   /* the next set (past the last: harmless) */
        if (how & MC_FLAGS) mc_reset_b(st, fl); else mc_reset_a(st, fl);
        v = mc_draw(obj, ms, mtx, how);
        known = MC_W(D_REPEAT);
        if (!known) {
            k++;
            MC_W(D_MSIDX) = k;
            if (k >= n) { mc_run.m = 0; return v; }
        }
    }
    mc_run.m = 0;
    MC_W(D_NODE) = MC_W(sets + n * 0x24u - 0x14u);   /* the list ends on a set that is not drawn */
    MC_W(D_MSIDX) = n;
    if (how & MC_FLAGS) mc_reset_b(1, fl);
    return 1;
}
/* 0x533680 (obj, sub-object, matrices, node status lists, count, mode): every mesh set once per instance.  Mode 0: the matrices through a list of pointers (0: that
 * instance is left out), else 64 bytes apart.  Instances whose matrix differs in the position only (all rings of a kind turn as one): the light matrix is of the
 * rotation alone (dc_gp_light3), so it is in VU1 already, and the mesh goes as one like the mesh before it but for its matrix (GP_CALL_NEXTM).  So is the matrix of the rings' environment map: 0x51E560 (kind 2, 0x3F0-0x3F3) reads the
 * first two rows of the rotation and the kept matrix at *0x873C90 (0x51E640 multiplies by all of m; kind 3 lies at 0x3F4-0x3F7, where programs keep a stack). */
static int mc_moved(uint32_t a, uint32_t b) {   /* two affine matrices with the same rotation, bit for bit */
    const uint32_t *const p = (const uint32_t *)(uintptr_t)a, *const q = (const uint32_t *)(uintptr_t)b;
    return !((p[0] ^ q[0]) | (p[1] ^ q[1]) | (p[2] ^ q[2]) | (p[4] ^ q[4]) | (p[5] ^ q[5]) | (p[6] ^ q[6]) | (p[8] ^ q[8]) | (p[9] ^ q[9]) | (p[10] ^ q[10])
        | (p[3] | p[7] | p[11] | q[3] | q[7] | q[11]) << 1 | (p[15] ^ 0x3F800000u) | (q[15] ^ 0x3F800000u));
}
/* Small rings (dc_nncull.c): the last dc_nncull_flat instances of the list, all of them in the last drawn one's rotation and none hidden, are drawn flat in one tag */
extern uint32_t dc_nncull_flat __attribute__((weak));
extern void dc_gp_rings(uint32_t, uint32_t, uint32_t, uint32_t) __attribute__((weak));
static __attribute__((noinline)) int mc_flat(uint32_t last, uint32_t mats, uint32_t nsts, int32_t i, int32_t n) {
    for (; i < n; i++) {
        const uint32_t m = MC_W(mats + 4u * (uint32_t)i), l = nsts ? MC_W(nsts + 4u * (uint32_t)i) : 0;
        if (!m || !mc_moved(last, m) || (l && MC_W(l + (MC_W(D_NODE) << 2)))) return 0;
    }
    return 1;
}
static __attribute__((noinline)) void mc_inst(uint32_t obj, uint32_t sub, uint32_t mats, uint32_t nsts, int32_t n, uint32_t mode) {
    MC_AUTO uint32_t buf[16] __attribute__((aligned(16)));
    const uint32_t fl0 = MC_W(sub);
    const int32_t flat = !mode && dc_gp_rings && &dc_nncull_flat ? n - (int32_t)dc_nncull_flat : n;   /* the small ones, behind the others */
    MC_D;
    for (uint32_t k = 0, ms = MC_W(sub + 8); (int32_t)k < (int32_t)MC_W(sub + 4); k++, ms += 0x24u) {
        MC_W(D_MSIDX) = k;
        MC_W(D_NODE) = MC_W(ms + 0x10);
        mc_reset_a(0, fl0);
        const uint32_t mi = MC_W(ms + 0x18), vi = MC_W(ms + 0x1C);
        D_(0x74) = D_(0x70); D_(0x7C) = D_(0x78);
        D_(0x70) = mi; D_(0x8C) = MC_W(obj + 0x14) + (mi << 3);
        D_(0x78) = vi; D_(0x90) = MC_W(obj + 0x1C) + (vi << 3);
        D_(0xA8) = 0;
        const mc_fn mat = MC_W(D_MATCB) ? func_00522D50 : func_005246B0;
        if (!MC_CALL1(mat, 0x0089C870u)) continue;
        D_(0x134) = D_(0x134) | D_(0x138);
        uint32_t last = 0;                                        /* the matrix of the instance drawn before, 0: the next one goes the whole way */
        for (int32_t i = 0; i < n; i++) {
            if (last && i >= flat && (D_(0x138) & 0x1Fu) == 0x10u && mc_flat(last, mats, nsts, i, n)) { dc_gp_rings(D_(0x90), last, mats + 4u * (uint32_t)i, (uint32_t)(n - i)); break; }
            const uint32_t m = mode ? mats + 64u * (uint32_t)i : MC_W(mats + 4u * (uint32_t)i);
            if (!mode && !m) continue;
            D_(0x98) = m;
            const uint32_t l = nsts ? MC_W(nsts + 4u * (uint32_t)i) : 0;
            D_(0x9C) = l;
            if (__wrap_func_00533220(l ? MC_W(l + (MC_W(D_NODE) << 2)) : 0)) continue;
            const uint32_t ve = D_(0x90), env = D_(0x138) & 0x1Fu, prim = MC_W(ve) & 0x00FF0000u;
            if (last && mc_moved(last, m)) {
                dc_gp_mvp(D_PROJ, m);
                dc_gp_kick_next(ve, GP_CALL_NEXTM);
                last = m;
                continue;
            }
            if (!D_(0x114)) { dc_mat4_x(MC_BUF(buf), 0x00768BF0u, m); func_00523300(MC_BUF(buf)); }
            dc_gp_mvp(D_PROJ, m);
            switch (env) {
            case 2: func_0051E640(m, 3); break;
            case 8: func_0051E640(m, 2); break;
            case 3: MC_CALL2(mips_resolve_w(MC_W(D_ENVFN), 0, 0, 0), m, 3); mc_cam_again(); break;
            case 0x10: MC_CALL2(mips_resolve_w(MC_W(D_ENVFN), 0, 0, 0), m, 2); mc_cam_again(); break;
            default: break;
            }
            if (prim) { func_0052F940(ve, MC_W(obj + 0x24) + (MC_W(ms + 0x20) << 3)); continue; }
            func_00523060(ve);
            last = dc_gp_kick_next && (!env || (env == 0x10u && MC_W(D_ENVFN) == 0x0051E560u)) ? m : 0;   /* (that map's matrix is of the rotation alone; the others' is not) */
        }
    }
}
uint32_t __wrap_func_00533680(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1) {
    const struct mc_ctx prev = mc; const uint32_t pk = mc_kind;
    mc.obj = a0; mc.sub = a1; mc.mtx = a2; mc.pal = 0; mc_kind = 3;
    mc_seen = 1;
    mc_inst(a0, a1, a2, a3, (int32_t)t0, t1);
    mc_seen = 0;
    mc = prev; mc_kind = pk; mc_pal.obj = 0;
    return 0;
}
/* four arguments, not MC_ARGS: the game's callers store no stack arguments, so the word a fifth argument (or the `how` of a
 * tail call) would sit in is theirs: 0x532F30 keeps its node status pointer there (tools/audit/argslots.py) */
#define MC_ARGS4 uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3
#define MC_ARGS5 MC_ARGS4, uint32_t t0
uint32_t __wrap_func_00523640(MC_ARGS4) { return mc_loop(a0, a1, a2, a3, MC_PAL); }
uint32_t __wrap_func_005327C0(MC_ARGS4) { return mc_loop(a0, a1, a2, a3, 0); }
uint32_t __wrap_func_00532C40(MC_ARGS4) { return mc_loop(a0, a1, a2, a3, MC_FLAGS); }
uint32_t __wrap_func_0052C660(MC_ARGS4) { return mc_loop(a0, a1, a2, a3, MC_FLAGS | MC_PAL); }

/* ---- whole object (obj, matrix or palette, node status, type mask, flags) ----
 *   func_00532A40, func_00532F30 (flags & ~2): one matrix; func_005239A0, func_0052CA90 (flags & ~2): a palette.
 * They walk the sub-objects the type mask selects (mask 0x80000000, or type & (mask & 7) and type & (mask & 0x300)): skinned ones (0x200)
 * to 0x5233A0 / 0x52C2E0 with a palette, left out with one matrix; the rest to mc_loop. Around the walk they only submit: the begin / end
 * list entries (0x5371C0, 0x523B80), with one matrix the light matrix (0x523300 / 0x52BAA0) and the product with the projection to VU1, and
 * the draw state words the next object draw sets again. When every mesh set the walk would reach is skipped anyway (node
 * status bit 0, or culled above) nothing of that is made. The node status pass before it (0x5325B0 -> 0x5165D0, which
 * also writes globals) is not touched. Drawn as it is: flags & 1 (0x52BC00 returns early), flags & 0x1100 (GS state
 * packets of 0x51E810 / 0x51E9E0), a pending repeat pass, no sub-objects, no usable camera, primitive-list sets, skinned sub-objects. */
static int mc_object_skipped(uint32_t obj, uint32_t mtx, uint32_t nst, uint32_t mask, uint32_t flags, uint32_t pal) {
    if ((flags & 0x1101u) || MC_W(D_REPEAT)) return 0;
    const uint32_t nsub = MC_W(obj + 0x38);
    if (!nsub) return 0;
    const uint32_t how = pal | (mc_cam_get() ? MC_CULL : 0);
    uint32_t sub = MC_W(obj + 0x3C);
    for (uint32_t i = 0; i < nsub; i++, sub += 0x14u) {
        const uint32_t ty = MC_W(sub);
        if (mask != 0x80000000u && !((ty & mask & 7u) && (ty & mask & 0x300u))) continue;
        if (ty & 0x200u) { if (pal) return 0; continue; }
        const uint32_t k = mc_next(obj, sub, mtx, nst, how, 0);
        if (k < MC_W(sub + 4)) { mc_first.sub = sub; mc_first.k = k; mc_first.how = how & MC_CULL; return 0; }   /* the loop starts there */
    }
    return 1;
}
uint32_t func_0052BC00(uint32_t), func_0051E9E0(void), func_0051E810(void), func_00523B80(void);
uint32_t __wrap_func_005233A0(MC_ARGS), __wrap_func_0052C2E0(MC_ARGS);
static __attribute__((noinline)) uint32_t mc_object(uint32_t obj, uint32_t mtx, uint32_t nst, uint32_t mask, uint32_t flags, uint32_t how) {
    const uint32_t nsub = MC_W(obj + 0x38);
    if (!nsub) return 0;
    mc_seen = 1;
    mc_part = dc_nncull_part ? dc_nncull_part() : 0.0f;
    if (mc_object_skipped(obj, mtx, nst, mask, flags, how & MC_PAL)) { DC_STAT(dc_meshcull_st.objskip++); mc_part = 0.0f; mc_seen = 0; return 0; }
    DC_STAT(dc_meshcull_st.objdraw++);
    MC_D;
    if (how == (MC_PAL | MC_FLAGS) && func_0052BC00(flags)) { mc_part = 0.0f; mc_seen = 0; return 1; }
    D_(0x94) = obj; D_(0x98) = mtx; D_(0x9C) = nst; D_(0xA0) = mask; D_(0xA4) = flags;
    D_(0x70) = 0xFFFFFFFFu; D_(0x78) = 0xFFFFFFFFu;
    if (how == MC_FLAGS && func_0052BC00(flags)) { mc_part = 0.0f; mc_seen = 0; return 1; }
    if (!(how & MC_FLAGS)) D_(0xC0) = flags >> 1 & 1;
    dc_gp_reg0(0x1A);
    MC_W(0x00873D20u) = 0;
    if (D_(0x150)) {   /* what the last draw left set: unknown now */
        for (uint32_t o = 0x154; o <= 0x170; o += 4) if (o != 0x158) MC_W(0x0089C800u + o) = 0xFFFFFFFFu;
        D_(0x17C) = 0xFFFFFFFFu; D_(0x180) = 0xFFFFFFFFu; D_(0x184) = 0;
    }
    if (how & MC_FLAGS) {
        if (flags & 0x100u) func_0051E9E0(); else if (flags & 0x1000u) func_0051E810();
    }
    if (!(how & MC_PAL)) {
        if (!(how & MC_FLAGS)) { dc_mat4_x(0x0089ED90u, D_LIGHTM, mtx); func_00523300(0x0089ED90u); }
        else if (!D_(0x114)) { dc_mat4_x(0x0089EDD0u, D_LIGHTM, mtx); func_0052BAA0(0x0089EDD0u); }
        dc_gp_mvp(D_PROJ, mtx);
    }
    uint32_t sub = MC_W(obj + 0x3C);
    for (uint32_t i = 0; i < nsub; i++, sub += 0x14u) {
        const uint32_t ty = MC_W(sub);
        if (mask != 0x80000000u && !((ty & mask & 7u) && (ty & mask & 0x300u))) continue;
        D_(0x88) = i;
        if (!(MC_W(sub) & 0x200u)) mc_loop(obj, sub, mtx, nst, how);
        else if (how & MC_PAL) (how & MC_FLAGS ? __wrap_func_0052C2E0 : __wrap_func_005233A0)(obj, sub, mtx, nst, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    if (how & MC_FLAGS) { D_(0x118) = 0; D_(0x124) = 0; }
    const uint32_t v = func_00523B80();
    mc_first.sub = 0;
    mc_part = 0.0f; mc_seen = 0;
    return v;
}
uint32_t __wrap_func_00532A40(MC_ARGS5) { return mc_object(a0, a1, a2, a3, t0, 0); }
uint32_t __wrap_func_00532F30(MC_ARGS5) { return mc_object(a0, a1, a2, a3, t0, MC_FLAGS); }
uint32_t __wrap_func_005239A0(MC_ARGS5) { return mc_object(a0, a1, a2, a3, t0, MC_PAL); }
uint32_t __wrap_func_0052CA90(MC_ARGS5) { return mc_object(a0, a1, a2, a3, t0, MC_PAL | MC_FLAGS); }

extern uint32_t dc_nncull_dist __attribute__((weak)), dc_nncull_small __attribute__((weak));   /* dc_nncull.c: the draw distance (not in the host test) */
void dc_nnmesh_report(void) __attribute__((weak));   /* dc_vu1.c: the "nnmesh:" line */
void dc_strip_report(void) __attribute__((weak));    /* dc_strip.c: "strips:" */
void dc_meshcull_report(void) {   /* PROF windows, after the "gamecut:" line (src/platform/dc_gamecut.c) */
    if (dc_nnmesh_report) dc_nnmesh_report();
    if (dc_strip_report) dc_strip_report();
    const struct dc_meshcull_stats *s = &dc_meshcull_st;
    printf("meshcull: %lu mesh sets tested, culled %lu near, %lu far, %lu side; not tested: %lu no camera, %lu loop "
           "state mismatch; one-matrix object draws %lu, skipped whole %lu; course models past the draw distance %lu, small objects %lu\n", (unsigned long)s->tested,
           (unsigned long)s->cull_near, (unsigned long)s->cull_far, (unsigned long)s->cull_side, (unsigned long)s->nocam,
           (unsigned long)s->nomatch, (unsigned long)s->objdraw, (unsigned long)s->objskip,
           (unsigned long)(&dc_nncull_dist ? dc_nncull_dist : 0), (unsigned long)(&dc_nncull_small ? dc_nncull_small : 0));
    const struct dc_meshcull_skin_stats *k = &dc_meshcull_skin;
    printf("meshcull: skinned mesh sets %lu after material setup: %lu tested, culled %lu near, %lu far, %lu side; not "
           "tested: %lu render state, %lu format, %lu no camera, %lu loop state mismatch, %lu repeat pass\n",
           (unsigned long)k->seen, (unsigned long)k->tested, (unsigned long)k->cull_near, (unsigned long)k->cull_far,
           (unsigned long)k->cull_side, (unsigned long)k->state, (unsigned long)k->fmt, (unsigned long)k->nocam,
           (unsigned long)k->nomatch, (unsigned long)k->repeat);
}
