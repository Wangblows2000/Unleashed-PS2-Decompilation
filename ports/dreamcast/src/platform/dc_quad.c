/* One textured quad straight to four TA vertex entries: the packet of an effect particle (dc_particle.c pt_draw: matrix, program start, 4 vertices, MSCNT in one
 * DMA tag; dc_vu1.c quad_packet), program d8dd38e2 (colour in the vertices, clipped at VF16.w).  Through the kernels each of them cost an init, the
 * constants' build and a batch: ~10,000 cycles.  The words are those of dc_vu1_native.c pass2_c and ta_vert (x y cut to 1/16, fog to a byte, back
 * faces by the sign of VF16.z), but for the last bits of u v, on the host: tests/vu1/quad_eq.sh.  The SH-4 build contracts to fmac, so there x y can
 * be 1/16 GS pixel off the kernels'. */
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

/* in: header {4, -, -, 4 * 208}, GIF tag, 4 x {x y z -, r g b a (integers), s t - -}.  The program's init is noted (dc_vu1.c note_init), its constants are
 * those in memory.  1 = done (drawn, or nothing of it to be seen); 0 = nothing changed: the packet's codes one by one */
int dc_quad_draw(dc_vu1_t *v, const uint32_t *in) {
    DC_TP_SYNC();
    /* (PRIM: the particles' or the meshes', PRMODE has the rest of it) */
    const uint32_t rt[4] = { 0x8004u, in[5], 0x412u, 0 }, ro[4] = { 0x8000u | ROOM / 2, in[5], 0x412u, 0 };
    const dc_vq_t *const m = v->mem;
    const float *const M = m[508].f, *const A = m[730].f, *const B = m[731].f, *const f24 = m[218].f, *const f25 = m[219].f, *const g = m[506].f;
    if (((in[0] ^ 4) | (in[3] ^ 832) | (in[4] ^ rt[0]) | (uint32_t)((in[5] != 0x30024000u) & (in[5] != 0x300E4000u)) | (in[6] ^ rt[2]) | in[7]) || !(m[220].u[0] & m[221].u[0] & 0xFFFF)
        || A[3] != 1.0f || !dc_vu1_ta_on) { dc_quad_stats.other++; return 0; }
    const float lo = g[3], hi = m[507].f[3];
    float x[4], y[4], q[4];
    const float *p = (const float *)in + 8;
    if (!((lo > 1.0e-6f) & (hi > lo))) { dc_quad_stats.other++; return 0; }
    uint32_t far = 0;
    for (int i = 0; i < 4; i++, p += 12) {
        const float w = ((M[3] * p[0] + M[7] * p[1]) + M[11] * p[2]) + M[15];
        if (!((lo < w) & (w < hi))) { dc_quad_stats.near++; return 0; }
        const float r = 1.0f / w;
        const float c0 = ((M[0] * p[0] + M[4] * p[1]) + M[8] * p[2]) + M[12], c1 = ((M[1] * p[0] + M[5] * p[1]) + M[9] * p[2]) + M[13];
        q[i] = r;
        x[i] = c0 * A[0] * r + B[0]; y[i] = c1 * A[1] * r + B[1];
        far |= (uint32_t)!((x[i] > 8.0f) & (x[i] < 4088.0f) & (y[i] > 8.0f) & (y[i] < 4088.0f));   /* (the clipper's window: beyond it the library cuts) */
    }
    if (far) { dc_quad_stats.near++; return 0; }
    {   /* back faces: the program's ADC bit of vertex 2 and 3 */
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
    for (int i = 1; i < 4; i++) { if (q[i] < ql) { ql = q[i]; l = i; } if (q[i] > qh) { qh = q[i]; h = i; } }
    {
        float r[6] __attribute__((aligned(8)));
        if (gs_pvr_vu_window(rt, r)) {
            il = r[4]; ih = r[5];
            if ((ql > il) & (qh < ih)) {                          /* beyond one edge, the depth fit left alone: not drawn */
                uint32_t o = 15;
                for (int i = 0; i < 4; i++) o &= (uint32_t)(x[i] < r[0]) | (uint32_t)(x[i] > r[1]) << 1 | (uint32_t)(y[i] < r[2]) << 2 | (uint32_t)(y[i] > r[3]) << 3;
                if (o) { dc_quad_stats.out++; goto done; }        /* (a batch that is open stays open) */
            }
        }
    }
    if (st && !dc_vu1n_run_open(ro, st)) { dc_quad_stats.state++; return 0; }
    if (!k->mode) { if (st) gs_pvr_vu_cancel(); dc_quad_stats.state++; return 0; }
    uint32_t am = 255;
    for (int i = 0; i < 4; i++) { const uint32_t a = in[15 + 12 * i] & 255; if (a < am) am = a; }
    /* (k->own is 0 here: gs_pvr.c puts the depth steps into the entries when it takes them, as for the kernels) */
    k->npos = 4; k->ndraw = 2; k->amin = am; k->qlo = ql; k->qhi = qh;
#define ZF(i) ((float)(int32_t)(((uint32_t)(int32_t)((zz(M, (const float *)in + 8 + 12 * (i)) * A[2] * q[i] + B[2]) * 16.0f) >> 4 & 0xFFFFFF) >> 1) * 2.0f)
#define zz(M, p) (((M[2] * (p)[0] + M[6] * (p)[1]) + M[10] * (p)[2]) + M[14])
    k->zlo = k->zhi = 0.0f;
    if (!((ql >= il) & (qh <= ih))) { k->zlo = ZF(l); k->zhi = ZF(h); }   /* (inside the known range nobody reads them) */
    if (!gs_pvr_vu_fuse_done(k, 4)) { if (st) gs_pvr_vu_cancel(); dc_quad_stats.state++; return 0; }
    {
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
        uint32_t *const f = dc_vu1n_fb_last;                      /* the last vertex, for the batch's end */
        const uint32_t *const z = k->d - 8;
        w = in + 44;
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
void dc_quad_report(void) {                                       /* (counted in NOSTATS builds too) */
    const dc_quad_stats_t *const s = &dc_quad_stats;
    printf("quads: drawn %lu, outside %lu, state draws nothing %lu; to the kernels: near plane / window %lu, state %lu, other %lu\n", (unsigned long)s->drawn,
           (unsigned long)s->out, (unsigned long)s->undrawn, (unsigned long)s->near, (unsigned long)s->state, (unsigned long)s->other);
}
