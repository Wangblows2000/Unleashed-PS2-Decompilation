/* dc_strip.c in_front: batches of a program that does not cut (DC_STRIP_NC) whose sphere reaches behind the eye while every vertex is in front (backdrops).  TEST ONLY; tests/vu1/front_eq.sh
 * Random cameras, 1-40 wide batches, every vertex in front and inside the clipper's window.  With their true spheres strip_run and plain_go must draw the triangles that they draw
 * with spheres of next to nothing (no batch near then), all batches, and the depth range must hold every vertex drawn.  In every third case one vertex is behind the eye: the run ends before its batch. */
#define main far_main
#include "far_eq.c"
#undef main
#ifndef FCASES
#define FCASES 2000
#endif
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~3u) | 1u | 1u << 18);
    uint32_t bad = 0, wide = 0, all = 0, ends = 0, tris = 0;
    for (int i = 0; i < 256; i++) al[i] = c8[i] = (uint8_t)i;
    for (int c = 0; c < FCASES; c++) {
        static dc_vu1_t v; dc_nm1_t h; memset(&h, 0, sizeof h);
        dc_vu1_ta_on = 1; step = 1.0f;
        S.r->gen = dc_vu1_kgen; S.r->fam = DC_STRIP_NC; S.r->gz = S.r->gw = 0; S.r->cull = PVR_CULLING_SMALL; S.r->orth = 0;
        S.r->lo = 1.0e-6f; S.r->hi = 3.0e38f; S.r->fa = 100; S.r->fb = 10; S.r->uv[0] = S.r->uv[2] = 1.0f / 4096; S.r->uv[1] = S.r->uv[3] = S.r->xu = S.r->xv = 0;
        float R[3][3];                                            /* a rotation: Gram-Schmidt */
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) R[i][j] = rf(-1, 1);
            for (int m = 0; m < i; m++) { float s = 0; for (int j = 0; j < 3; j++) s += R[i][j] * R[m][j]; for (int j = 0; j < 3; j++) R[i][j] -= s * R[m][j]; }
            float l = 0; for (int j = 0; j < 3; j++) l += R[i][j] * R[i][j];
            if (l < 0.05f) { i--; continue; }                     /* (nearly in the others' plane) */
            l = 1 / __builtin_sqrtf(l); for (int j = 0; j < 3; j++) R[i][j] *= l;
        }
        const float f[2] = { rf(200, 700), rf(200, 700) }, T[3] = { rf(-2, 2), rf(-2, 2), rf(-2, 2) };
        for (int j = 0; j < 4; j++) { const float a = j < 3 ? R[0][j] : T[0], b = j < 3 ? R[1][j] : T[1], w = j < 3 ? R[2][j] : T[2];
            S.r->R[0][j] = a * f[0] + 2048 * w; S.r->R[1][j] = b * f[1] + 2048 * w; S.r->R[2][j] = w * 1000.0f; S.r->R[3][j] = w; }
        win[0] = 1728; win[1] = 2368; win[2] = 1824; win[3] = 2272;
        const float l0 = win[4] = rf(0.1f, 0.5f), h0 = win[5] = rf(0.6f, 3.0f);
        const uint32_t at0 = rnd() % CH, nt = 1 + rnd() % 40, stop = c % 3 == 2 ? rnd() % nt : nt;
        uint32_t *p = rec, sn[40];
        h.grid[0] = h.grid[1] = h.grid[2] = -64; h.grid[3] = 128.0f / 65535;   /* (the farthest vertex: 1700 / 200 * 3.9 + 2 a side) */
        for (uint32_t i = 0; i < nt; i++) {
            const uint32_t n = 3 + rnd() % (DC_NM1_VMAX - 2); const float wc = rf(0.3f, 3);
            float C[3] = { 0, 0, 0 }; uint32_t *const p0 = p;
            for (uint32_t m = 0; m < n; m++, p += 5) {
                float w = wc * rf(0.7f, 1.3f); const float e[3] = { rf(-1700, 1700) / f[0] * w - T[0], rf(-1700, 1700) / f[1] * w - T[1], 0 };
                if (i == stop && m == n / 2) w = -w;
                p[0] = rnd(); p[4] = rnd() | 0xFF000000u;
                for (int j = 0; j < 3; j++) { const float x = R[0][j] * e[0] + R[1][j] * e[1] + R[2][j] * (w - T[2]); ((f32a *)p)[1 + j] = x; C[j] += x; }
            }
            float r = 0; pk[i].ns = n << 26; pk[i].z = 255; h.nv += n;
            for (int j = 0; j < 3; j++) { pk[i].q[j] = (uint16_t)(int32_t)((C[j] / (float)(int32_t)n - h.grid[j]) / h.grid[3]); C[j] = h.grid[j] + (float)pk[i].q[j] * h.grid[3]; }
            for (uint32_t m = 0; m < n; m++) { float l = 0; for (int j = 0; j < 3; j++) { const float x = ((f32a *)p0)[5 * m + 1 + j] - C[j]; l += x * x; } if (l > r) r = l; }
            sn[i] = (uint32_t)(int32_t)(__builtin_sqrtf(r) / h.grid[3]) + 2; if (sn[i] > 65535) sn[i] = 65535;
            float w = T[2]; for (int j = 0; j < 3; j++) w += R[2][j] * C[j];
            wide += w - (float)(int32_t)sn[i] * h.grid[3] < 0; all++;
        }
        h.nb = nt; H.h = h; H.all.am = 255; H.all.q[0] = H.all.q[1] = H.all.q[2] = 32768; H.all.r2 = H.all.rmax = 65535; H.all.rsmin = 0;
        uint32_t n0 = 0, w0 = 0;
        for (int i = 0; i < 3; i++) {                             /* 0: strip_run without spheres; 1, 2: strip_run, plain_go with them */
            const uint32_t *pp = rec, top[2] = { 0, 0 }, nn = i ? nt : stop; uint32_t w;
            for (uint32_t j = 0; j < nt; j++) { pk[j].r = i ? (uint16_t)sn[j] : 1; pk[j].rs = 65535; }
            kl = l0; kh = h0; anew(at0); v.tpc = 47; S.r->wok = 0; NQ.r = NULL;
            const float wn[4] = { win[0], win[1], win[2], win[3] }; if (!i) { win[0] = win[2] = 100; win[1] = win[3] = 3996; }      /* (a point's sphere says nothing about the edges) */
            const uint32_t got = !nn ? 0 : i < 2 ? strip_run(&v, DC_STRIP_NC, &H.h, pk, nn, &pp, top, 0, NULL) : (gs_pvr_vu_run(0x1C, &S, 0), plain_go(&H.h, 1 << 20, &pp, 0))      /* (room for all: it does not ask again) */;
            dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
            memcpy(win, wn, sizeof wn);
            const uint32_t e = got ? ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3) : at0, t = seen(pool, at0, e, &w);
            float qa = 3e38f, qb = 0; for (uint32_t j = at0; j < e; j++) { const float q = ((f32a *)pool)[8 * j + 3]; if (q < qa) qa = q; if (q > qb) qb = q; }      /* the depths drawn */
            if (!i) { n0 = t; w0 = w; tris += t; ends += stop < nt; }
            if (got != stop || t != n0 || w != w0 || (i && e != at0 && (kh * 1.0001f < qb || kl > qa * 1.0001f)))
                if (bad++ < 6) printf("FRONT_EQ case %d.%d: %lu batches, %lu triangles seen, else %lu, %lu\n", c, i, (unsigned long)got, (unsigned long)t, (unsigned long)stop, (unsigned long)n0);
            memset(pool + 8 * at0, 0xA5, 32 * (e - at0));
        }
    }
    printf("FRONT_EQ %d meshes, %lu batches, %lu with a sphere that reaches behind the eye, %lu meshes with a vertex there; %lu triangles seen; pool faults %lu; bad %lu\n", FCASES, (unsigned long)all, (unsigned long)wide,
           (unsigned long)ends, (unsigned long)tris, (unsigned long)fault, (unsigned long)bad);
    for (;;) thd_sleep(100);
}
