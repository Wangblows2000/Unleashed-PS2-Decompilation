/* The quad packet of dc_particle.c (22 quadwords, dc_quad.c) against the same codes in its three former packets through the VU1 kernels' C passes, over
 * ta_stub.c: TA entries, VIF / VU state for what follows.  TEST ONLY (tests/vu1/quad_eq.sh) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include VU1_C
#include "dc_vu1_ta.h"
#include "dc_quad.h"
static uint32_t gifs, dropped;
const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
void dc_gif_stream(const uint64_t *p, uint32_t q) { (void)p; (void)q; gifs++; }
int gs_pvr_prmode(uint32_t v) { (void)v; return 1; }
void ta_stub_reset(void); const uint32_t *ta_stub_pool(uint32_t *n); void ta_stub_eol(void);
extern float ta_stub_win[6], ta_stub_zf; extern int ta_stub_off;
/* dc_strip.c's part of the init note: only its presence is asked */
uint32_t dc_strip_run(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const struct dc_nnmesh_pk *t, uint32_t n, const uint32_t **p, const uint32_t top[2]) { abort(); }
/* the kernels' run helpers are SH-4 only: the same over the stub */
uint32_t dc_vu1n_run_room(const uint32_t *tag) { return dc_vu1_ta_sopen && gs_pvr_vu_fuse2(tag, &dc_vu1n_fb_k, 1) ? 1000 : 0; }
int dc_vu1n_run_open(const uint32_t *tag, int st) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    if (!gs_pvr_vu_open(tag, k, st)) return 0;
    ++dc_vu1n_fb_gen; k->ntri = 0; k->pre = 0; k->last = NULL; return 1;
}
static float rf(float a, float b) { return a + (b - a) * (float)(rand() / (double)RAND_MAX); }
static uint32_t cl = 4, wl = 4; static unsigned vc[128], ub, mb;
static void con(uint32_t ad, const void *p, uint32_t n) {
    static uint32_t w[4 * 40]; w[0] = 0x01000404u; w[1] = w[2] = 0; w[3] = 0x6C000000u | n << 16 | ad; memcpy(w + 4, p, 16 * n);
    if (dc_vu1_packet(w, n + 1, &cl, &wl) != DC_PKT_CONST) abort();
}
static void material(int seed, int cull) {
    srand(seed);
    float f[4][4] = { { 0 } }; uint32_t u[2][4] = { { 0x8001, 0x10000000, 0xE, 0 }, { 0, 0, 0x1B, 0 } };
    con(504, u, 2);
    const float g[2][4] = { { 0, 0, cull ? cull > 0 ? 1 : -1 : 0, 1.0f }, { 4095, 4095, 0, 65536.0f } }; con(506, g, 2);
    const float s[2][4] = { { 320, -224, 8388607, 1 }, { 2048, 2048, 8388607, 0 } }; con(730, s, 2);
    const float o[2][4] = { { rf(-1, 1), rf(-1, 1), 0, rf(200, 400) }, { rf(.5, 2), rf(.5, 2), 0, rf(-2000, 100) } }; con(218, o, 2);
    f[0][0] = 0; uint32_t on[4] = { 1, 0, 0, 0 }; con(220, on, 1);
    const float c[4][4] = { { 1, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0 }, { 0, 128, 128, 0 } }; con(496, c, 4);
    float id[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 }; con(1008, id, 4); con(1016, id, 4); con(1020, id, 4);
}
static void quad(uint32_t *w, int kind) {      /* kind: 0 on the screen, 1 anywhere, 2 through the near plane */
    memset(w, 0, 88 * 4);
    float *m = (float *)w + 4;
    const float d = kind == 2 ? rf(-2, 4) : rf(5, 900), sz = rf(.1f, 60), a = rf(0, 6.28f), e = kind ? 3 : .7f;
    m[0] = sz * cosf(a); m[1] = sz * sinf(a); m[4] = -sz * sinf(a); m[5] = sz * cosf(a); m[10] = 1; m[3] = rf(-.02f, .02f) * sz; m[7] = rf(-.02f, .02f) * sz;
    m[12] = rf(-e, e) * d; m[13] = rf(-e, e) * d; m[14] = -d * .9f; m[15] = d;
    w[0] = 0x01000404u; w[3] = 0x6C0401FCu; w[20] = 0x03000000u; w[21] = 0x02000200u; w[22] = 0x14000000u; w[24] = 0x01000404u; w[27] = 0x6C0E0200u;
    w[28] = 4; w[31] = 832; w[32] = 0x8004; w[33] = 0x30024000u; w[34] = 0x412;
    for (int i = 0; i < 4; i++) {
        uint32_t *v = w + 36 + 12 * i; float *f = (float *)v;
        f[0] = i & 2 ? .5f : -.5f; f[1] = i & 1 ? .5f : -.5f; f[8] = i & 2 ? 1 : 0; f[9] = i & 1; f[8] += rf(0, 1); f[9] += rf(0, 1);
        for (int j = 0; j < 4; j++) v[4 + j] = i ? w[40 + j] : rand() % 129;
    }
    w[84] = 0x17000000u;
}
/* the same quad as the game's three streams (VIF codes), PRIM as the meshes' */
static void streams(const uint32_t *q) {
    static uint32_t c[64] __attribute__((aligned(16))); uint32_t *d = c + 3;
    *d++ = 0x01000404u; *d++ = 0x6C028000u; memcpy(d, q + 28, 32); d[5] = 0x300E4000u; d += 8; *d++ = 0x01000103u;
    *d++ = 0x78048002u; for (int i = 0; i < 4; i++, d += 3) memcpy(d, q + 36 + 12 * i, 12);
    *d++ = 0x7E04C003u; for (int i = 0; i < 4; i++) { const uint32_t *v = q + 40 + 12 * i; *d++ = v[0] | v[1] << 8 | v[2] << 16 | v[3] << 24; }
    *d++ = 0x74048004u; for (int i = 0; i < 4; i++, d += 2) memcpy(d, q + 44 + 12 * i, 8);
    *d++ = 0x17000000u;
    dc_vu1_vif1_run(c + 3, (uint32_t)(d - (c + 3)), vc, &ub, &mb, &cl, &wl);
}
/* the codes of a quad from an address that is no multiple of 16: no stream-direct match, one by one through the kernels */
static void codes(const uint32_t *q) {
    static uint32_t c[70] __attribute__((aligned(16))); memcpy(c + 2, q + 24, 256);
    dc_vu1_vif1_run(c + 2, 64, vc, &ub, &mb, &cl, &wl);
}
static uint32_t A[8 * 4096], B[8 * 4096], C[8 * 4096];
static uint32_t run(const uint32_t *q, int n, int one, uint32_t *out, uint32_t *state) {
    ta_stub_reset(); gifs = 0;
    for (int i = 0; i < n; i++, q += 88) {
        if (one >= 2) {
            if (dc_vu1_packet(q, 5, &cl, &wl) != DC_PKT_CONST || dc_vu1_packet(q + 20, 1, &cl, &wl) != DC_PKT_INIT) abort();
            if (one == 2) streams(q); else { static uint32_t c[64] __attribute__((aligned(16))); memcpy(c, q + 24, 256); dc_vu1_vif1_run(c, 64, vc, &ub, &mb, &cl, &wl); }   /* 3: one V4-32 UNPACK */
            cl = wl = 4;
        } else if (one) { if (dc_vu1_packet(q, 22, &cl, &wl) != DC_PKT_QUAD) { printf("quad_eq: packet not recognised\n"); exit(1); }
            if (dc_vu1_ta_sopen && dc_vu1n_fb_k.d > dc_vu1n_fb_k.dend) { printf("quad_eq: beyond the chunk\n"); exit(1); } }
        else {
            if (dc_vu1_packet(q, 5, &cl, &wl) != DC_PKT_CONST || dc_vu1_packet(q + 20, 1, &cl, &wl) != DC_PKT_INIT) abort();
            codes(q);
        }
    }
    if (dc_vu1_ta_sopen) dc_vu1_ta_close();
    ta_stub_eol();
    uint32_t c; const uint32_t *p = ta_stub_pool(&c); memcpy(out, p, 32 * c);
    state[0] = dc_vu1.tpc; state[1] = dc_vu1.tops; state[2] = cl; state[3] = wl; state[4] = ta_stub_off ? 0 : gifs;   /* (a state that draws nothing: the kernels hand some to the GIF, which drops them) */
    dc_vu1_sync(); memcpy(state + 5, dc_vu1.vf[1], 64); memcpy(state + 21, dc_vu1.vf[24], 64); state[37] = dc_vu1.vi[6]; state[38] = dc_vu1.vi[7]; memcpy(state + 39, dc_vu1.vf[16], 8);
    return c;
}
/* the strips with a vertex on this side of every edge of the drawn area (quads behind the guard band are sent to the PVR by the kernels wherever they are) */
static uint32_t seen(uint32_t *p, uint32_t n) {
    uint32_t o = 0, a = 0, out = 15;
    for (uint32_t i = 0; i < n; i++) {
        const float x = ((float *)p)[8 * i + 1], y = ((float *)p)[8 * i + 2];
        out &= (uint32_t)(x < 0.0f) | (uint32_t)(x > 640.0f) << 1 | (uint32_t)(y < 0.0f) << 2 | (uint32_t)(y > 480.0f) << 3;
        if (p[8 * i] != 0xF0000000u) continue;
        if (!out) { memmove(p + 8 * o, p + 8 * a, 32 * (i + 1 - a)); o += i + 1 - a; } else dropped++;
        a = i + 1; out = 15;
    }
    return o + (n - a) * 100000;                                  /* (an open strip at the end: an error) */
}
int main(int c, char **v) {
    static uint32_t q[88 * 60], S0[64], S1[64]; const int N = c > 1 ? atoi(v[1]) : 3000; long quads = 0, bad = 0, ent = 0, stepbad = 0, sbad = 0, sdrawn = 0, ubad = 0, udrawn = 0; float du = 0;
    dc_vu1_init(); dc_vu1.vf[0][3] = 1.0f; dc_vu1_ta_on = 1;
    for (unsigned i = 0; i < dc_vu1_nprogs; i++) if (dc_vu1_progs[i].key == 0xd8dd38e2u) {
        pm[0].a = (uint16_t)dc_vu1_progs[i].addr; pm[0].n = (uint16_t)dc_vu1_progs[i].num; pm[0].idx = (uint16_t)i; pm_n = 1; dc_vu1_prog_calls[i] = 1;
    }
    for (int r = 0; r < N; r++) {
        const int n = 1 + r % 50, kind = r % 3, cull = r % 7 == 3 ? 1 : r % 7 == 5 ? -1 : 0;
        ta_stub_off = r % 41 == 40;
        ta_stub_win[4] = r % 5 == 1 ? 3.0e38f : 1e-5f; ta_stub_win[5] = r % 5 == 1 ? -3.0e38f : .9f;
        srand(r + 1); for (int i = 0; i < n; i++) quad(q + 88 * i, kind);
        material(r, cull); const uint32_t a = seen(A, run(q, n, 0, A, S0));
        material(r, cull); const uint32_t b = seen(B, run(q, n, 1, B, S1));
        quads += n; ent += a;
        int e = a != b || memcmp(S0, S1, sizeof S0);
        /* behind eight depth steps (gs_pvr.c rs_z): the same but for 1 / w, once their factor (the kernels' first quad of a batch and the direct ones alike) */
        ta_stub_zf = 1.0f + 8.0f / 32768.0f; material(r, cull); const uint32_t c = seen(C, run(q, n, 1, C, S1)); ta_stub_zf = 1.0f;
        int es = b != c || memcmp(S0, S1, sizeof S0);
        const uint32_t dr = dc_quad_stats.drawn; static uint32_t D[8 * 4096], S2[64];
        material(r, cull); const uint32_t dn = seen(D, run(q, n, 2, D, S2)); sdrawn += dc_quad_stats.drawn - dr;
        if (kind == 2) S2[4] = S0[4];                              /* (near plane: the streams' handler sends its pieces in fewer GIF packets) */
        if (dn != b || memcmp(D, B, 32 * b) || memcmp(S0, S2, sizeof S0)) { if (sbad++ < 3) printf("round %d: as streams: entries %u %u, state %d\n", r, b, dn, memcmp(S0, S2, sizeof S0)); }
        const uint32_t dr3 = dc_quad_stats.drawn;
        material(r, cull); const uint32_t un = seen(D, run(q, n, 3, D, S2)); udrawn += dc_quad_stats.drawn - dr3;
        if (kind == 2) S2[4] = S0[4];
        if (un != b || memcmp(D, B, 32 * b) || memcmp(S0, S2, sizeof S0)) { if (ubad++ < 3) printf("round %d: as one UNPACK: entries %u %u, state %d\n", r, b, un, memcmp(S0, S2, sizeof S0)); }
        for (uint32_t i = 0; !es && i < 8 * b; i++) { float y; memcpy(&y, &B[i], 4); y *= 1.0f + 8.0f / 32768.0f; es = (i & 7) == 3 ? memcmp(&C[i], &y, 4) : C[i] != B[i]; }
        if (es && stepbad++ < 3) printf("round %d: entries %u %u behind the steps differ\n", r, b, c);
        for (uint32_t i = 0; !e && i < a; i++) for (int j = 0; j < 8; j++) {
            if (j != 4 && j != 5) e |= A[8 * i + j] != B[8 * i + j];
            else { const float x = ((float *)A)[8 * i + j], y = ((float *)B)[8 * i + j], d = fabsf(x - y); if (d > du) du = d; e |= !(d <= 2e-6f * (1 + fabsf(x))); }
        }
        if (e && bad++ < 5) { printf("round %d kind %d cull %d n %d: entries %u %u, state %d\n", r, kind, cull, n, a, b, memcmp(S0, S1, sizeof S0));
            for (uint32_t i = 0; i < 64; i++) if (S0[i] != S1[i]) { printf("  state %u: %08x %08x\n", i, S0[i], S1[i]); break; }
            for (uint32_t i = 0; i < 8 * (a < b ? a : b); i++) if (A[i] != B[i] && (i & 7) != 4 && (i & 7) != 5) { printf("  entry %u word %u: %08x %08x\n", i / 8, i & 7, A[i], B[i]); break; } }
    }
    const dc_quad_stats_t *s = &dc_quad_stats;
    printf("quad_eq: %s: %d rounds, %ld quads, %ld entries, largest u v difference %g; direct %u, outside %u, undrawn %u; to the kernels: near %u, state %u, other %u\n", bad ? "FAIL" : "PASS", N, quads, ent, du,
           s->drawn, s->out, s->undrawn, s->near, s->state, s->other);
    printf("quad_eq: behind depth steps: %ld rounds differ\n", stepbad);
    printf("quad_eq: as streams: %ld rounds differ, %ld quads direct\n", sbad, sdrawn);
    printf("quad_eq: as one UNPACK: %ld rounds differ, %ld quads direct\n", ubad, udrawn);
    return bad != 0 || stepbad || sbad || !sdrawn || ubad || udrawn != sdrawn || !s->drawn || !s->out || !s->near;
}
