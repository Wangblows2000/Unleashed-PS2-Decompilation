/* One textured quad straight to four TA vertex entries: the packet of an effect particle (dc_particle.c pt_draw: matrix, program start, 4 vertices, MSCNT in one
 * DMA tag; dc_vu1.c quad_packet), program d8dd38e2 (colour in the vertices, clipped at VF16.w).  Through the kernels each of them cost an init, the
 * constants' build and a batch: ~10,000 cycles.  The words are those of dc_vu1_native.c pass2_c and ta_vert (x y cut to 1/16, fog to a byte, back
 * faces by the sign of VF16.z), but for the last bits of u v, on the host: tests/vu1/quad_eq.sh.  The SH-4 build contracts to fmac, so there x y can
 * be 1/16 GS pixel off the kernels'.
 * A quad through the near plane or past the GS's coordinates (an effect round the camera) is cut here as well, a strip a triangle: through the library
 * path each cost ~90 us (c21b, Shamar day, 25 an update).  Same picture, other corners: cut at x y 8 / 4088, not at the library's window.
 * dc_quads_draw: the quads of one effect node (DC_QUADS, dc_quad.h) in groups of up to GROUP: state, room, window and depth range asked once a group. */
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_vu1_ta.h"
#include "dc_quad.h"
#include "dc_strip_s.h"                  /* DC_TP_SYNC */
#include "pvr_ta.h"
#define VTX 0xE0000000u
#define EOL 0xF0000000u
enum { ROOM = 64 };                      /* entries asked for: more than a quad's, as the kernels' packets */
dc_quad_stats_t dc_quad_stats;
typedef struct { float x, y, z, w, s, t, c[4], fog; } qv_t;   /* a corner in clip space */
enum { CUT = 9 };                        /* corners of a triangle cut by five planes, with one to spare */
typedef struct { qv_t v[2 * CUT]; int n[2]; } qcut_t;
static inline float clampf(float f) { return f > 0.0f ? f < 255.0f ? f : 255.0f : 0.0f; }
static inline float zcap(float z) { return z < 16777214.0f ? z : 16777214.0f; }
static float cut_d(const qv_t *a, int k, const float *A, const float *B, float lo) {   /* > 0: inside */
    switch (k) {
    case 0: return a->w - lo;
    case 1: return a->x * A[0] + (B[0] - 8.0f) * a->w;
    case 2: return (4088.0f - B[0]) * a->w - a->x * A[0];
    case 3: return a->y * A[1] + (B[1] - 8.0f) * a->w;
    default: return (4088.0f - B[1]) * a->w - a->y * A[1];
    }
}
/* the two triangles of the strip, cut and without the back faces, into q (corners side by side); their number */
static __attribute__((noinline)) int quad_cut(qcut_t *q, const uint32_t *in, const float *M, const float *A, const float *B, float lo, float side,
                                                const float *fg, float nfog) {   /* fg: fog = fg[0] + fg[4] / w; nfog: the corners on the near plane */
    qv_t c[4], t[CUT];
    const float *p = (const float *)in + 8;
    int all = 0;
    for (int i = 0; i < 4; i++, p += 12) {
        qv_t *const v = &c[i];
        v->x = ((M[0] * p[0] + M[4] * p[1]) + M[8] * p[2]) + M[12]; v->y = ((M[1] * p[0] + M[5] * p[1]) + M[9] * p[2]) + M[13];
        v->z = ((M[2] * p[0] + M[6] * p[1]) + M[10] * p[2]) + M[14]; v->w = ((M[3] * p[0] + M[7] * p[1]) + M[11] * p[2]) + M[15];
        v->s = p[8]; v->t = p[9]; v->fog = clampf(lo < v->w ? fg[0] + fg[4] / v->w : nfog);
        for (int j = 0; j < 4; j++) v->c[j] = (float)(int32_t)((const uint32_t *)p)[4 + j];
    }
    for (int k = 0, i = 0; k < 5; k++, i = 0) { while (i < 4 && !(cut_d(&c[i], k, A, B, lo) > 0.0f)) i++; if (i == 4) return 0; }   /* wholly outside: no cut to find it out */
    for (int h = 0; h < 2; h++) {
        qv_t *o = q->v + all;
        int n = 3;
        for (int i = 0; i < 3; i++) o[i] = c[h + i];
        for (int k = 0; k < 5 && n; k++) {
            float d[CUT];
            uint32_t neg = 0;
            for (int i = 0; i < n; i++) { d[i] = cut_d(&o[i], k, A, B, lo); neg += !(d[i] > 0.0f); }
            if (!neg) continue;
            int m = 0;
            if (neg < (uint32_t)n) for (int i = 0; i < n; i++) {
                const int j = i + 1 == n ? 0 : i + 1, a = d[i] > 0.0f, b = d[j] > 0.0f;
                if (m + a + (a != b) > CUT) { m = 0; break; }   /* (a sliver that rounding cuts into more pieces than there are: nothing of it is drawn) */
                if (a) t[m++] = o[i];
                if (a == b) continue;
                const qv_t *const f = a ? &o[i] : &o[j], *const g = a ? &o[j] : &o[i];   /* from the inside: both triangles make the same corner */
                const float u = a ? d[i] / (d[i] - d[j]) : d[j] / (d[j] - d[i]);
                qv_t *const e = &t[m++];
                e->x = f->x + (g->x - f->x) * u; e->y = f->y + (g->y - f->y) * u;
                e->z = f->z + (g->z - f->z) * u; e->w = f->w + (g->w - f->w) * u;
                e->s = f->s + (g->s - f->s) * u; e->t = f->t + (g->t - f->t) * u;
                for (int l = 0; l < 4; l++) e->c[l] = f->c[l] + (g->c[l] - f->c[l]) * u;
                e->fog = f->fog + (g->fog - f->fog) * u;
                if (!k) { e->w = lo; e->fog = clampf(nfog); }   /* (fog: the library's constant there; its z, 1, is right for a near plane at 1 only) */
            }
            for (int i = 0; i < m; i++) o[i] = t[i];
            n = m;
        }
        if (n && side != 0.0f) {                                  /* back faces: the sign of the whole polygon's area */
            float e = 0.0f;
            const float x0 = o[0].x / o[0].w, y0 = o[0].y / o[0].w;
            for (int i = 2; i < n; i++)
                e += (o[i - 1].x / o[i - 1].w - x0) * (o[i].y / o[i].w - y0) - (o[i].x / o[i].w - x0) * (o[i - 1].y / o[i - 1].w - y0);
            if ((e * A[0] * A[1] > 0.0f) != ((h ? -side : side) > 0.0f)) n = 0;
        }
        q->n[h] = n; all += n;
    }
    return all;
}
/* the corners as entries: a polygon is one strip, 0 1 n-1 2 n-2 .. */
static __attribute__((noinline)) void quad_put_cut(dc_vu1_ta_t *const k, const qcut_t *q, const float *x, const float *y, const float *qq,
                                                   const float *f24, const float *f25) {
    uint32_t e[8 * 2 * CUT] __attribute__((aligned(32))), *o = e;
    int at = 0;
    for (int h = 0; h < 2; at += q->n[h], h++) {
        const int n = q->n[h];
        for (int i = 0; i < n; i++, o += 8) {
            const int j = at + (i == 0 ? 0 : i & 1 ? (i + 1) / 2 : n - i / 2);
            const qv_t *const v = &q->v[j];
            float *const f = (float *)o;
            o[0] = i + 1 == n ? EOL : VTX;
            f[1] = ((float)(int32_t)(x[j] * 16.0f) - k->ofx) * k->kx; f[2] = ((float)(int32_t)(y[j] * 16.0f) - k->ofy) * k->ky;
            f[3] = qq[j];
            f[4] = (v->s * f25[0] + f24[0]) * k->ua + k->ub; f[5] = (v->t * f25[1] + f24[1]) * k->va + k->vb;
            o[6] = (uint32_t)k->alut[(int32_t)v->c[3] & 255] << 24 | k->rgbor | (uint32_t)k->c8[(int32_t)v->c[0] & 255] << 16
                 | (uint32_t)k->c8[(int32_t)v->c[1] & 255] << 8 | k->c8[(int32_t)v->c[2] & 255];
            o[7] = (255u - (uint32_t)(int32_t)v->fog) << 24 & k->fogmask;
        }
        if (n) { *k->less += (40 - k->vs) * (uint32_t)n - 12; k->ntri += (uint32_t)n - 2; }
    }
    const uint32_t *s = e;
    for (uint32_t w = (uint32_t)(o - e), a; w; w -= a, s += a) {
        if (k->d == k->dend) gs_pvr_vu_grow(k);
        a = (uint32_t)(k->dend - k->d); if (a > w) a = w;
        memcpy(k->d, s, 4 * a); k->d += a;
    }
    k->last = k->d - 8; k->pre = 3; k->nput += (uint32_t)(o - e) / 8;
}

/* in: header {4, -, -, 4 * 208}, GIF tag, 4 x {x y z -, r g b a (integers), s t - -}.  The program's init is noted (dc_vu1.c note_init), its constants are
 * those in memory.  1 = done (drawn, or nothing of it to be seen); 0 = nothing changed: the packet's codes one by one */
static __attribute__((noinline)) int quad_one(dc_vu1_t *v, const uint32_t *in, const float *const M) {   /* M: the matrix, which VU1 memory has at 508 */
    /* (PRIM: the particles' or the meshes', PRMODE has the rest of it) */
    const uint32_t rt[4] = { 0x8004u, in[5], 0x412u, 0 }, ro[4] = { 0x8000u | ROOM / 2, in[5], 0x412u, 0 };
    const dc_vq_t *const m = v->mem;
    const float *const A = m[730].f, *const B = m[731].f, *const f24 = m[218].f, *const f25 = m[219].f, *const g = m[506].f;
    if (((in[0] ^ 4) | (in[3] ^ 832) | (in[4] ^ rt[0]) | (uint32_t)((in[5] != 0x30024000u) & (in[5] != 0x300E4000u)) | (in[6] ^ rt[2]) | in[7]) || !(m[220].u[0] & m[221].u[0] & 0xFFFF)
        || A[3] != 1.0f || !dc_vu1_ta_on) { dc_quad_stats.other++; return 0; }
    const float lo = g[3], hi = m[507].f[3];
    float x[2 * CUT], y[2 * CUT], q[2 * CUT];
    static qcut_t cut;                                            /* (not on the stack: the common quad's words stay near r15) */
    int nv = 4;
    const float *p = (const float *)in + 8;
    if (!((lo > 1.0e-6f) & (hi > lo))) { dc_quad_stats.other++; return 0; }
    uint32_t far = 0, back = 0, side = 15;                       /* far: a corner beyond the window; side: an edge that all are beyond */
    for (int i = 0; i < 4; i++, p += 12) {
        const float w = ((M[3] * p[0] + M[7] * p[1]) + M[11] * p[2]) + M[15];
        if (!(w < hi)) { dc_quad_stats.near++; return 0; }
        if (!(lo < w)) { back++; continue; }
        const float r = 1.0f / w;
        const float c0 = ((M[0] * p[0] + M[4] * p[1]) + M[8] * p[2]) + M[12], c1 = ((M[1] * p[0] + M[5] * p[1]) + M[9] * p[2]) + M[13];
        q[i] = r;
        x[i] = c0 * A[0] * r + B[0]; y[i] = c1 * A[1] * r + B[1];
        const uint32_t o = (uint32_t)!(x[i] > 8.0f) | (uint32_t)!(x[i] < 4088.0f) << 1 | (uint32_t)!(y[i] > 8.0f) << 2 | (uint32_t)!(y[i] < 4088.0f) << 3;   /* (the clipper's window: beyond it the library cuts) */
        far |= o; side &= o;
    }
    if ((back == 4) | ((back == 0) & (side != 0))) { dc_quad_stats.out++; goto done; }
    if (__builtin_expect(far | back, 0)) {
        nv = quad_cut(&cut, in, M, A, B, lo, g[2], &f24[3], m[220].f[3]);
        if (!nv) { dc_quad_stats.out++; goto done; }
        for (int i = 0; i < nv; i++) { const float r = 1.0f / cut.v[i].w; q[i] = r; x[i] = cut.v[i].x * A[0] * r + B[0]; y[i] = cut.v[i].y * A[1] * r + B[1]; }
        dc_quad_stats.cut++;
    } else {   /* back faces: the program's ADC bit of vertex 2 and 3 */
        const float c2 = ((x[1] - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (y[1] - y[0])) * -g[2], c3 = ((x[2] - x[1]) * (y[3] - y[1]) - (x[3] - x[1]) * (y[2] - y[1])) * g[2];
        const uint32_t b2 = c2 >= __FLT_MIN__, b3 = c3 >= __FLT_MIN__;
        if (b2 | b3) { dc_quad_stats.other++; return 0; }          /* (no particle has it: the kernels) */
    }
    int st = 0;
    if (!dc_vu1_ta_sopen && (st = gs_pvr_vu_state(rt)) <= 0) {
        if (!st) { dc_quad_stats.state++; return 0; }
        dc_quad_stats.undrawn++;                                  /* no pixel of this state can be written */
        goto done;
    }
    if (dc_vu1_ta_sopen && dc_vu1n_run_room(rt) < ROOM) dc_vu1_ta_close();
    if (!dc_vu1_ta_sopen) {
        if (!st && (st = gs_pvr_vu_state(rt)) <= 0) { dc_quad_stats.state++; return 0; }
        gs_pvr_vu_room(ROOM);
    }
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    float ql = q[0], qh = q[0], il = 3.0e38f, ih = -3.0e38f;
    int l = 0, h = 0;
    for (int i = 1; i < nv; i++) { if (q[i] < ql) { ql = q[i]; l = i; } if (q[i] > qh) { qh = q[i]; h = i; } }
    {
        float r[6] __attribute__((aligned(8)));
        if (gs_pvr_vu_window(rt, r)) {
            il = r[4]; ih = r[5];
            if ((ql > il) & (qh < ih)) {                          /* beyond one edge, the depth fit left alone: not drawn */
                uint32_t o = 15;
                for (int i = 0; i < nv; i++) o &= (uint32_t)(x[i] < r[0]) | (uint32_t)(x[i] > r[1]) << 1 | (uint32_t)(y[i] < r[2]) << 2 | (uint32_t)(y[i] > r[3]) << 3;
                if (o) { dc_quad_stats.out++; goto done; }        /* (a batch that is open stays open) */
            }
        }
    }
    if (st && !dc_vu1n_run_open(ro, st)) { dc_quad_stats.state++; return 0; }
    if (!k->mode) { if (st) gs_pvr_vu_cancel(); dc_quad_stats.state++; return 0; }
    uint32_t am = 255;
    for (int i = 0; i < 4; i++) { const uint32_t a = in[15 + 12 * i] & 255; if (a < am) am = a; }
    /* (k->own is 0 here: gs_pvr.c puts the depth steps into the entries when it takes them, as for the kernels) */
    k->npos = (uint32_t)nv; k->ndraw = far | back ? (uint32_t)nv - 2 * ((cut.n[0] != 0) + (cut.n[1] != 0)) : 2; k->amin = am; k->qlo = ql; k->qhi = qh;
#define ZF(i) ((float)(int32_t)(((uint32_t)(int32_t)(ZG(i) * 16.0f) >> 4 & 0xFFFFFF) >> 1) * 2.0f)
#define ZG(i) (far | back ? zcap(cut.v[i].z * A[2] * q[i] + B[2]) : zz(M, (const float *)in + 8 + 12 * (i)) * A[2] * q[i] + B[2])   /* (a corner on the near plane: the last value, not round it) */
#define zz(M, p) (((M[2] * (p)[0] + M[6] * (p)[1]) + M[10] * (p)[2]) + M[14])
    k->zlo = k->zhi = 0.0f;
    if (!((ql >= il) & (qh <= ih))) { k->zlo = ZF(l); k->zhi = ZF(h); }   /* (inside the known range nobody reads them) */
    if (!gs_pvr_vu_fuse_done(k, (uint32_t)nv)) { if (st) gs_pvr_vu_cancel(); dc_quad_stats.state++; return 0; }
    if (far | back) quad_put_cut(k, &cut, x, y, q, f24, f25);
    else {
        uint32_t e[32] __attribute__((aligned(32)));
        const int cross = k->d + 32 > k->dend;
        uint32_t *const o = cross ? e : k->d;
        const uint8_t *const c8 = k->c8;
        const uint32_t *w = in + 8;
        uint32_t az = 0;                                          /* < 0: an alpha is 0 */
        for (int i = 0; i < 4; i++, w += 12) {
            float *const f = (float *)(o + 8 * i);
            const float s = ((const float *)w)[8], t = ((const float *)w)[9];
            float fog = f24[3] + f25[3] * q[i];
            fog = fog > 0.0f ? fog < 255.0f ? fog : 255.0f : 0.0f;
            o[8 * i] = i == 3 ? EOL : VTX;
            f[1] = ((float)(int32_t)(x[i] * 16.0f) - k->ofx) * k->kx; f[2] = ((float)(int32_t)(y[i] * 16.0f) - k->ofy) * k->ky;
            f[3] = q[i];
            f[4] = (s * f25[0] + f24[0]) * k->ua + k->ub; f[5] = (t * f25[1] + f24[1]) * k->va + k->vb;
            az |= (uint32_t)k->alut[w[7] & 255] - 1u;
            o[8 * i + 6] = (uint32_t)k->alut[w[7] & 255] << 24 | k->rgbor | (uint32_t)c8[w[4] & 255] << 16 | (uint32_t)c8[w[5] & 255] << 8 | c8[w[6] & 255];
            o[8 * i + 7] = (255u - (uint32_t)(int32_t)fog) << 24 & k->fogmask;
        }
        if (cross) {
            const uint32_t a = (uint32_t)(k->dend - k->d);
            memcpy(k->d, e, 4 * a); k->d = k->dend; gs_pvr_vu_grow(k);
            memcpy(k->d, e + a, 4 * (32 - a)); k->d += 32 - a;
        } else k->d += 32;
        k->last = k->d - 8; k->pre = 3; k->nput += 4; k->ntri += 2;
        *k->less += 160 - (4 * k->vs + 12);
        if (qh < 1.0f / TA_FAR_W) ta_far(k->less, k->d, 4, ~az >> 31);
    }
    {
        uint32_t *const f = dc_vu1n_fb_last;                      /* the last vertex, for the batch's end */
        const uint32_t *const z = k->d - 8, *const w = in + 44;
        f[0] = z[4]; f[1] = z[5]; f[2] = z[3]; f[3] = 0; f[4] = w[4]; f[5] = w[5]; f[6] = w[6]; f[7] = w[7];
        f[8] = f[9] = f[10] = 0; f[11] = (255u - (z[7] >> 24)) << 4;
        dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
        dc_vu1_ta_sopen = 1;
    }
    dc_quad_stats.drawn++;
done:
    v->tpc = 96;
    return 1;
}
int dc_quad_draw(dc_vu1_t *v, const uint32_t *in) { DC_TP_SYNC(); return quad_one(v, in, v->mem[508].f); }

/* quad i of a DC_QUADS packet as dc_particle.c's packet of 22 quadwords */
void dc_quads_one(const uint32_t *w, uint32_t i, uint32_t *o) {
    const uint32_t *const q = w + DC_QUADS_HEAD + DC_QUADS_EACH * i, *c = w + 4, k = q[16];
    const float *const uv = (const float *)w + 16, *const d = (const float *)q + 17;
    memset(o, 0, 4 * 88);
    o[0] = 0x01000404u; o[3] = 0x6C0401FCu;
    memcpy(o + 4, q, 64);
    o[20] = 0x03000000u; o[21] = 0x02000200u; o[22] = 0x14000000u;
    o[24] = 0x01000404u; o[27] = 0x6C0E0200u; o[28] = 4; o[31] = 832; o[32] = 0x8004u; o[33] = 0x30024000u; o[34] = 0x412u;
    uint32_t *p = o + 36;
    for (int j = 0; j < 4; j++, p += 12, c += 3) {
        p[0] = c[0]; p[1] = c[1]; p[2] = c[2];
        p[4] = k & 255; p[5] = k >> 8 & 255; p[6] = k >> 16 & 255; p[7] = k >> 24;
        ((float *)p)[8] = d[0] + uv[j]; ((float *)p)[9] = uv[4 + j] + d[1];
    }
    o[84] = 0x17000000u;
}
/* quads i.. of the packet; the number of the first one that is left to the kernels (the packet's count: none).  As dc_quad_draw: the program's init noted.
 * A quad that has to be cut, or a group whose depth range is refused, goes through quad_one. */
enum { GROUP = 15 };                                              /* 60 entries: inside ROOM */
/* a quad's matrix in the matrix unit; a corner through it: x, y and w (z is asked for two corners of a group only) */
#if defined(__sh__)
static inline void qm_load(const float *m) {   /* 16 byte aligned */
    __asm__ __volatile__("fschg\n\tfmov.d @%0+,xd0\n\tfmov.d @%0+,xd2\n\tfmov.d @%0+,xd4\n\tfmov.d @%0+,xd6\n\tfmov.d @%0+,xd8\n\tfmov.d @%0+,xd10\n\t"
                         "fmov.d @%0+,xd12\n\tfmov.d @%0+,xd14\n\tfschg" : "+r"(m) : "m"(*(const float (*)[16])m));
}
static inline float qm_put(const float *p, float *cx, float *cy) {
    register float x __asm__("fr0") = p[0], y __asm__("fr1") = p[1], z __asm__("fr2") = p[2], w __asm__("fr3") = 1.0f;
    __asm__ __volatile__("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w));
    *cx = x; *cy = y;
    return w;
}
static inline void line_first(uint32_t *o, uint32_t v) {   /* all 8 words of the line are written: it need not be read */
    register uint32_t a __asm__("r0") = v;
    __asm__ __volatile__("movca.l %1,@%2" : "=m"(*o) : "z"(a), "r"(o));
}
#else
static const float *qm;
static inline void qm_load(const float *m) { qm = m; }
static inline float qm_put(const float *p, float *cx, float *cy) {
    *cx = ((qm[0] * p[0] + qm[4] * p[1]) + qm[8] * p[2]) + qm[12]; *cy = ((qm[1] * p[0] + qm[5] * p[1]) + qm[9] * p[2]) + qm[13];
    return ((qm[3] * p[0] + qm[7] * p[1]) + qm[11] * p[2]) + qm[15];
}
static inline void line_first(uint32_t *o, uint32_t v) { *o = v; }
#endif
uint32_t dc_quads_draw(dc_vu1_t *v, const uint32_t *w, uint32_t i) {
    DC_TP_SYNC();
    static const uint32_t rt[4] = { 0x8004u, 0x30024000u, 0x412u, 0 }, ro[4] = { 0x8000u | ROOM / 2, 0x30024000u, 0x412u, 0 };
    const uint32_t n = w[1];
    const dc_vq_t *const m = v->mem;
    const float *const A = m[730].f, *const B = m[731].f, *const f24 = m[218].f, *const f25 = m[219].f, *const g = m[506].f;
    const float lo = g[3], hi = m[507].f[3], side = g[2], ax = A[0], ay = A[1], bx = B[0], by = B[1];
    if (!(m[220].u[0] & m[221].u[0] & 0xFFFF) || A[3] != 1.0f || !dc_vu1_ta_on || !((lo > 1.0e-6f) & (hi > lo))) return i;
    const float *const c = (const float *)w + 4, *const uv = c + 12;
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    v->tpc = 96;
    while (i < n) {
        float x[4 * GROUP], y[4 * GROUP], q[4 * GROUP], r[6] __attribute__((aligned(8)));
        const uint32_t *of[GROUP];
        uint32_t cnt = 0, am = 255, alone = 0, j = i;
        int st = 0, il = 0, ih = 0;
        if (!dc_vu1_ta_sopen && (st = gs_pvr_vu_state(rt)) <= 0) {
            if (!st) return i;
            dc_quad_stats.undrawn += n - i;
            return n;
        }
        if (dc_vu1_ta_sopen && dc_vu1n_run_room(rt) < ROOM) dc_vu1_ta_close();
        if (!dc_vu1_ta_sopen) {
            if (!st && (st = gs_pvr_vu_state(rt)) <= 0) return i;
            gs_pvr_vu_room(ROOM);
        }
        const int win = gs_pvr_vu_window(rt, r);
        for (; j < n && cnt < GROUP; j++) {
            const uint32_t *const e = w + DC_QUADS_HEAD + DC_QUADS_EACH * j;
            const float *p = c;
            float *const X = x + 4 * cnt, *const Y = y + 4 * cnt, *const Q = q + 4 * cnt;
            uint32_t bad = 0;
            __builtin_prefetch(e + DC_QUADS_EACH); __builtin_prefetch(e + DC_QUADS_EACH + 8);
            qm_load((const float *)e);
            for (int a = 0; a < 4; a++, p += 3) {
                float c0, c1;
                const float z = qm_put(p, &c0, &c1), t = 1.0f / z, xx = c0 * ax * t + bx, yy = c1 * ay * t + by;
                Q[a] = t; X[a] = xx; Y[a] = yy;
                bad |= (uint32_t)!(lo < z) | (uint32_t)!(z < hi) | (uint32_t)!(__builtin_fabsf(xx - 2048.0f) < 2040.0f) | (uint32_t)!(__builtin_fabsf(yy - 2048.0f) < 2040.0f);   /* 8 .. 4088 */
            }
            const float c2 = ((X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0])) * -side, c3 = ((X[2] - X[1]) * (Y[3] - Y[1]) - (X[3] - X[1]) * (Y[2] - Y[1])) * side;
            if (bad | (uint32_t)(c2 >= __FLT_MIN__) | (uint32_t)(c3 >= __FLT_MIN__)) { alone = 1; break; }
            if (win && ((X[0] < r[0]) | (X[0] > r[1]) | (Y[0] < r[2]) | (Y[0] > r[3]))) {   /* beyond one edge, the depth fit left alone: not drawn */
                uint32_t o = 15;
                for (int a = 0; a < 4; a++) o &= (uint32_t)(X[a] < r[0]) | (uint32_t)(X[a] > r[1]) << 1 | (uint32_t)(Y[a] < r[2]) << 2 | (uint32_t)(Y[a] > r[3]) << 3;
                for (int a = 0; a < 4; a++) o &= -(uint32_t)((Q[a] > r[4]) & (Q[a] < r[5]));
                if (o) { dc_quad_stats.out++; continue; }
            }
            if (e[16] >> 24 < am) am = e[16] >> 24;
            of[cnt++] = e;
        }
        if (cnt) {
            const uint32_t nv = 4 * cnt;
            for (uint32_t a = 1; a < nv; a++) { if (q[a] < q[il]) il = (int)a; if (q[a] > q[ih]) ih = (int)a; }
            if (st && !dc_vu1n_run_open(ro, st)) return i;
            if (!k->mode) { if (st) gs_pvr_vu_cancel(); return i; }
            k->npos = nv; k->ndraw = 2 * cnt; k->amin = am; k->qlo = q[il]; k->qhi = q[ih]; k->zlo = k->zhi = 0.0f;
            if (!win || !((q[il] >= r[4]) & (q[ih] <= r[5]))) {
                for (int h = 0; h < 2; h++) {
                    const int a = h ? ih : il;
                    const float *const M = (const float *)of[a >> 2], *const p = c + 3 * (a & 3);
                    const float z = zz(M, p) * A[2] * q[a] + B[2], f = (float)(int32_t)(((uint32_t)(int32_t)(z * 16.0f) >> 4 & 0xFFFFFF) >> 1) * 2.0f;
                    if (h) k->zhi = f; else k->zlo = f;
                }
            }
            if (!gs_pvr_vu_fuse_done(k, nv)) {                    /* one by one: some of them may pass */
                static uint32_t o[88] __attribute__((aligned(16)));
                if (st) gs_pvr_vu_cancel();
                for (; i < j; i++) { dc_quads_one(w, i, o); if (!quad_one(v, o + 28, (const float *)o + 4)) return i; }
            } else {
                /* (copies: what is written into the entries could be any of them, for all the compiler knows) */
                const uint8_t *const c8 = k->c8, *const al = k->alut;
                const uint32_t fm = k->fogmask, near = k->qlo >= 1.0f / TA_FAR_W;
                const float kx = k->kx, ky = k->ky, ox = k->ofx, oy = k->ofy, fa = f24[3], fb = f25[3], du = f25[0] * k->ua, dv = f25[1] * k->va;
                float us[4], vs[4];
                uint32_t t = 0;
                for (int h = 0; h < 4; h++) { us[h] = (uv[h] * f25[0] + f24[0]) * k->ua + k->ub; vs[h] = (uv[4 + h] * f25[1] + f24[1]) * k->va + k->vb; }
                for (uint32_t b = 0; b < cnt; b++) {
                    uint32_t e[32] __attribute__((aligned(32)));
                    const int over = k->d + 32 > k->dend;
                    uint32_t *const o = over ? e : k->d;
                    const float *const X = x + 4 * b, *const Y = y + 4 * b, *const Q = q + 4 * b, *const d = (const float *)of[b] + 17;
                    const uint32_t rgba = of[b][16], a = al[rgba >> 24];
                    const uint32_t col = a << 24 | k->rgbor | (uint32_t)c8[rgba & 255] << 16 | (uint32_t)c8[rgba >> 8 & 255] << 8 | c8[rgba >> 16 & 255];
                    const float d0 = d[0] * du, d1 = d[1] * dv;
                    for (int h = 0; h < 4; h++) {
                        uint32_t *const w8 = o + 8 * h;
                        float *const f = (float *)w8;
                        const float qa = Q[h];
                        line_first(w8, h == 3 ? EOL : VTX);
                        f[1] = ((float)(int32_t)(X[h] * 16.0f) - ox) * kx; f[2] = ((float)(int32_t)(Y[h] * 16.0f) - oy) * ky;
                        f[3] = qa;
                        f[4] = us[h] + d0; f[5] = vs[h] + d1;
                        w8[6] = col;
                        w8[7] = fm ? (255u - (uint32_t)(int32_t)clampf(fa + fb * qa)) << 24 & fm : 0;
                    }
                    if (over) {
                        t = (uint32_t)(k->dend - k->d);
                        memcpy(k->d, e, 4 * t); k->d = k->dend; gs_pvr_vu_grow(k);
                        memcpy(k->d, e + t, 4 * (32 - t)); k->d += 32 - t;
                    } else k->d += 32;
                    *k->less += 160 - (4 * k->vs + 12);
                    if (!near && !((Q[0] >= 1.0f / TA_FAR_W) | (Q[1] >= 1.0f / TA_FAR_W) | (Q[2] >= 1.0f / TA_FAR_W) | (Q[3] >= 1.0f / TA_FAR_W))) ta_far(k->less, k->d, 4, ~(a - 1u) >> 31);
                }
                k->last = k->d - 8; k->pre = 3; k->nput += nv; k->ntri += 2 * cnt;
                {
                    uint32_t *const f = dc_vu1n_fb_last;          /* the last vertex, for the batch's end */
                    const uint32_t *const z = k->d - 8, rgba = of[cnt - 1][16];
                    f[0] = z[4]; f[1] = z[5]; f[2] = z[3]; f[3] = 0; f[4] = rgba & 255; f[5] = rgba >> 8 & 255; f[6] = rgba >> 16 & 255; f[7] = rgba >> 24;
                    f[8] = f[9] = f[10] = 0; f[11] = (255u - (z[7] >> 24)) << 4;
                    dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
                    dc_vu1_ta_sopen = 1;
                }
                dc_quad_stats.drawn += cnt;
            }
        }
        i = j;
        if (alone) {
            static uint32_t o[88] __attribute__((aligned(16)));
            dc_quads_one(w, i, o);
            if (!quad_one(v, o + 28, (const float *)o + 4)) return i;
            i++;
        }
    }
    return n;
}
void dc_quad_report(void) {                                       /* (counted in NOSTATS builds too) */
    const dc_quad_stats_t *const s = &dc_quad_stats;
    printf("quads: drawn %lu, outside %lu, state draws nothing %lu; to the kernels: far plane %lu, state %lu, other %lu; cut here %lu\n", (unsigned long)s->drawn,
           (unsigned long)s->out, (unsigned long)s->undrawn, (unsigned long)s->near, (unsigned long)s->state, (unsigned long)s->other, (unsigned long)s->cut);
}
