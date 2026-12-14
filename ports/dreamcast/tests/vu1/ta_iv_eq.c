/* Direct TA strip convert from compact records (dc_vu1_native.c ta_scan + dc_vu1n_ta_conv) vs the GIF-word convert it
 * replaced (ta_conv / ta_step / ta_put_vert, kept below as the reference): random strip packets (ADC runs, Q <= ZMIN /
 * zero / negative / NaN, colour words above 255, modes 0-2, alut c8 or constant, fog / DECAL), random pool chunk sizes and
 * start offsets (grow before, inside and after runs), joined (sum) packets.  Compares the pool words, the grow points,
 * d / last / pre / pfx / nput / ntri.  Host only (the C paths); the SH-4 assembly is compared with ta_ivert on SH-4
 * (vstress -DDC_VU1N_XYCHECK: "TA convert check").
 *   make -f tests/vu1/Makefile ta_iv_eq */
#include "dc_vu1_native.c"
#include <stdio.h>
#include <stdlib.h>

/* VU0 tables dc_vu1.c refers to (generated with the VU0 programs; weak: a full gen set wins) */
const dc_vu1_prog_t dc_vu0_progs[1] __attribute__((weak));
const unsigned dc_vu0_nprogs __attribute__((weak)) = 0;
uint32_t dc_vu0_vi[32] __attribute__((weak));
float dc_vu0_vf[32][4] __attribute__((weak)), dc_vu0_acc[4] __attribute__((weak)), dc_vu0_q __attribute__((weak)),
      dc_vu0_i __attribute__((weak));
void __attribute__((weak)) dc_gif_stream(const uint64_t *p, uint32_t qwc) { (void)p; (void)qwc; }   /* dc_vu1.c's GIF sink */
#define PW (8 * 4096)
static uint32_t pool[2][PW + 64];
static uint32_t pcur[2], cs, side, glog[2][256], gn[2];
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) {          /* next chunk of cs entries, the commit point logged */
    uint32_t *const b = pool[side];
    if (gn[side] < 256) glog[side][gn[side]++] = (uint32_t)(k->d - b);
    k->d = b + pcur[side]; k->dend = k->d + 8 * cs; pcur[side] += 8 * cs;
    return k->d;
}
/* ---- reference: the GIF-word strip convert (b129 dc_vu1_native.c, C path) */
static void ref_put_vert(dc_vu1_ta_t *k, uint32_t **pd, uint32_t **pdend, const uint32_t *w) {
    uint32_t *d = *pd;
    if (d == *pdend) { k->d = d; d = gs_pvr_vu_grow(k); *pdend = k->dend; }
    uint32_t e[8];
    ta_vert(k, w, e);
    memcpy(d, e, sizeof e);
    k->last = d; *pd = d + 8; k->nput++;
}
static void ref_step(dc_vu1_ta_t *k, uint32_t **pd, uint32_t **pdend, const uint32_t *w, uint32_t i) {
    const int p3 = i >= 3 && !TA_ADC(w - 12);
    if (TA_ADC(w)) { if (p3) k->last[0] = TA_EOL; return; }
    if (!p3) { ref_put_vert(k, pd, pdend, w - 24); ref_put_vert(k, pd, pdend, w - 12); }
    ref_put_vert(k, pd, pdend, w);
}
static void ref_conv(dc_vu1_ta_t *k, const uint32_t *g, uint32_t n, const int sum) {
    k->last = NULL;
    if (!sum) { k->nput = 0; k->ntri = 0; }
    uint32_t *d = k->d, *dend = k->dend;
    for (uint32_t i = 2; i < n; i++) ref_step(k, &d, &dend, g + 12 * i, i);
    k->d = d;
    k->ntri += k->ndraw;
    k->pre = TA_ADC(g + 12 * (n - 1)) ? 2 : 3;
    if (k->pre == 2) { ta_vert(k, g + 12 * (n - 2), k->pfx[0]); ta_vert(k, g + 12 * (n - 1), k->pfx[1]); }
}
/* ---- random data */
static uint32_t rs = 12345;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float lo, float hi) { return lo + (hi - lo) * (float)(rnd() & 0xFFFFFF) / 16777216.0f; }
static uint32_t f2u(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static uint32_t rq_word(void) {
    switch (rnd() % 16) {
    case 0: return 0;                       /* +0 */
    case 1: return 0x80000000u;             /* -0 */
    case 2: return f2u(-rf(0.01f, 4.0f));
    case 3: return f2u(1e-25f);             /* Q * Q underflows */
    case 4: return f2u(5e-9f);              /* <= ZMIN */
    case 5: return 0x7FC00000u;             /* NaN */
    case 6: return 0x7F800000u;             /* +inf */
    default: return f2u(rf(0.001f, 8.0f));
    }
}
static uint8_t c8t[256], akt[256];
int main(int argc, char **argv) {
    const uint32_t iters = argc > 1 ? (uint32_t)atoi(argv[1]) : 200000;
    for (int i = 0; i < 256; i++) c8t[i] = i >= 128 ? 255 : (uint8_t)(i * 2);
    static uint32_t g[12 * 64] __attribute__((aligned(16)));
    uint32_t bad = 0, tot = 0, ents = 0, adcp = 0;
    for (uint32_t it = 0; it < iters; it++) {
        const uint32_t n = 2 + rnd() % 39, pa = rnd() % 4;   /* ADC probability: 0, 1/8, 1/3, 1/2 */
        for (uint32_t i = 0; i < n; i++) {
            uint32_t *w = g + 12 * i;
            w[0] = f2u(rf(-2.0f, 2.0f)); w[1] = f2u(rf(-2.0f, 2.0f)); w[2] = rq_word(); w[3] = 0;
            w[4] = rnd() % 300; w[5] = rnd() % 300; w[6] = rnd() % 300; w[7] = rnd() % 300;
            w[8] = rnd() % 8 ? (rnd() & 0xFFFF) : rnd(); w[9] = rnd() % 8 ? (rnd() & 0xFFFF) : rnd();
            w[10] = rnd();
            const int adc = pa == 0 ? 0 : pa == 1 ? rnd() % 8 == 0 : pa == 2 ? rnd() % 3 == 0 : rnd() % 2;
            w[11] = (rnd() & ~0x8000u) | (adc ? 0x8000u : 0);
        }
        dc_vu1_ta_t k0 __attribute__((aligned(32)));
        memset(&k0, 0, sizeof k0);
        k0.kx = rf(0.01f, 2.0f); k0.ky = rf(0.01f, 2.0f); k0.ofx = rf(0.0f, 4096.0f); k0.ofy = rf(0.0f, 4096.0f);
        k0.ua = rf(-1.0f, 1.0f); k0.ub = rf(-1.0f, 1.0f); k0.va = rf(-1.0f, 1.0f); k0.vb = rf(-1.0f, 1.0f);
        k0.fu0 = rf(0.0f, 1.0f); k0.fv0 = rf(0.0f, 1.0f); k0.zsub = rf(0.0f, 1e6f); k0.zmul = rf(-1e-6f, 1e-6f); k0.zadd = rf(0.0f, 1.0f);
        k0.fogmask = rnd() & 1 ? 0xFF000000u : 0; k0.rgbor = rnd() % 4 ? 0 : 0xFFFFFFu;
        k0.c8 = c8t;
        if (rnd() & 1) k0.alut = c8t; else { memset(akt, (int)(rnd() & 255), sizeof akt); k0.alut = akt; }
        k0.mode = rnd() % 3;
        const int sum = rnd() % 4 == 0;
        if (sum) { k0.nput = rnd() % 100; k0.ntri = rnd() % 100; }
        ta_scan(&k0, g, n, 1);                       /* scan fields + the records (ta_ivb) */
        adcp += k0.ndraw + 2 != n;
        cs = 1 + rnd() % 12;
        const uint32_t room = rnd() % (cs + 1);
        dc_vu1_ta_t k[2] __attribute__((aligned(32)));
        for (int s = 0; s < 2; s++) {
            memset(pool[s], 0xA5, sizeof pool[s]);
            k[s] = k0; k[s].d = pool[s]; k[s].dend = pool[s] + 8 * room; pcur[s] = 8 * room; gn[s] = 0;
            side = s;
            if (s == 0) ref_conv(&k[0], g, n, sum); else dc_vu1n_ta_conv(&k[1], ta_ivb, n, sum);
        }
        tot++;
        const uint32_t used = (uint32_t)(k[0].d - pool[0]);
        ents += k[0].nput - (sum ? k0.nput : 0);
        int ok = memcmp(pool[0], pool[1], sizeof pool[0]) == 0 && gn[0] == gn[1] && !memcmp(glog[0], glog[1], 4 * gn[0])
                 && k[0].d - pool[0] == k[1].d - pool[1] && k[0].dend - pool[0] == k[1].dend - pool[1]
                 && (k[0].last ? k[1].last && k[0].last - pool[0] == k[1].last - pool[1] : !k[1].last)
                 && k[0].pre == k[1].pre && k[0].nput == k[1].nput && k[0].ntri == k[1].ntri
                 && (k[0].pre != 2 || !memcmp(k[0].pfx, k[1].pfx, sizeof k[0].pfx));
        if (!ok && bad++ < 5)
            printf("ta_iv_eq: packet %lu differs (n %lu mode %lu sum %d cs %lu room %lu used %lu ndraw %lu)\n", (unsigned long)it,
                   (unsigned long)n, (unsigned long)k0.mode, sum, (unsigned long)cs, (unsigned long)room, (unsigned long)used,
                   (unsigned long)k0.ndraw);
    }
    printf("ta_iv_eq: %lu packets (%lu with ADC), %lu entries, %lu differing\n", (unsigned long)tot, (unsigned long)adcp,
           (unsigned long)ents, (unsigned long)bad);
    return bad != 0;
}
