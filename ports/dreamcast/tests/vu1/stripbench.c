/* Cycles of the VU1 mesh path in the cache simulator (docs/SH4_PERF.md "Cache simulator").  TEST ONLY.
 * The embedded corpus (sd_corpus: a native corpus, tests/vu1/vmc_nm1.py), every mesh through the game's VIF1 path with the
 * direct TA path over tests/vu1/ta_stub.c, again and again; sb_upd is stored once per round (cachesim's updaddr).
 *   tests/vu1/stripbench.sh CORPUS */
#include <kos.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_sd.h"
#include "vmc.h"
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];
extern uint8_t sd_corpus[], sd_corpus_end[];
void dc_vu1_ta_close(void); void ta_stub_reset(void); uint32_t ta_stub_hash(uint32_t *nent); uint32_t ta_stub_pool_hash(void);
const uint32_t *ta_stub_pool(uint32_t *nent);
volatile uint32_t sb_upd;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { (void)p; (void)qwc; }
#ifdef SB_CMP                       /* a second native corpus of the same meshes by the kernels (vmc_nm1.py without PVR colours): entries compared */
#include "dc_strip.h"
extern uint8_t sd_corpus2[], sd_corpus2_end[];
static uint32_t other[8 * 16384];
static float fa(uint32_t a, uint32_t b, int rel) {
    union { uint32_t u; float f; } x, y; x.u = a; y.u = b;
    const float d = __builtin_fabsf(x.f - y.f), m = __builtin_fabsf(y.f); return !rel ? d : m > 0.0f ? d / m : d;
}
static void compare(vmc_t *v) {
    vmc_t o; uint32_t same = 0, eol = 0, nc = 0, nm = 0, dc = 0; float mx = 0, mq = 0, mu = 0;
    if (vmc_open(&o, sd_corpus2, (uint32_t)(sd_corpus2_end - sd_corpus2)) || o.h->nmesh != v->h->nmesh) { printf("STRIPCMP: corpora differ\n"); return; }
    for (uint32_t i = 0; i < v->h->nmesh; i++) {
        uint32_t a, b; const uint32_t *p;
        ta_stub_reset(); vmc_kick(&o, i, VMC_PATH_VIF); dc_vu1_ta_close(); p = ta_stub_pool(&a); memcpy(other, p, 32 * a);
        ta_stub_reset(); vmc_kick(v, i, VMC_PATH_VIF); dc_vu1_ta_close(); p = ta_stub_pool(&b);
        nm += b;
        if (a != b) { if (nc++ < 12) printf("STRIPCMP: mesh %lu entries %lu, kernels %lu\n", (unsigned long)i, (unsigned long)b, (unsigned long)a); continue; }
        for (uint32_t j = 0; j < a; j++) {
            const uint32_t *x = p + 8 * j, *y = other + 8 * j; float d;
            eol += x[0] != y[0]; same++;
            for (int k = 1; k < 3; k++) if ((d = fa(x[k], y[k], 0) / (1.0f + __builtin_fabsf(((const float *)y)[k]) * 0.001f)) > mx) { mx = d; if (d > 0.13f) printf("STRIPCMP: mesh %lu entry %lu word %d %08lx %08lx\n", (unsigned long)i, (unsigned long)j, k, (unsigned long)x[k], (unsigned long)y[k]); }
            if ((d = fa(x[3], y[3], 1)) > mq) mq = d;
            for (int k = 4; k < 6; k++) if ((d = fa(x[k], y[k], 0)) > mu) mu = d;
            for (int k = 6; k < 8; k++) for (int s = 0; s < 32; s += 8) { const int e = (int)(x[k] >> s & 255) - (int)(y[k] >> s & 255); const uint32_t g = (uint32_t)(e < 0 ? -e : e); if (g > dc) { dc = g; printf("STRIPCMP: mesh %lu entry %lu word %d %08lx %08lx\n", (unsigned long)i, (unsigned long)j, k, (unsigned long)x[k], (unsigned long)y[k]); } }
        }
    }
    printf("STRIPCMP: %lu entries, %lu compared, %lu meshes with another count; command words %lu, x y %d/1000 px (+ 1/1000 of it), 1/w %d * 2^-30, u v %d/1000000, colour / fog %lu\n",
           (unsigned long)nm, (unsigned long)same, (unsigned long)nc, (unsigned long)eol, (int)(mx * 1000.0f), (int)(mq * 0x1p30f), (int)(mu * 1e6f), (unsigned long)dc);
    dc_strip_report();
}
#endif
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();
    vmc_t v;
    if (vmc_open(&v, sd_corpus, (uint32_t)(sd_corpus_end - sd_corpus))) { printf("STRIPBENCH: corpus rejected\n"); return 1; }
    dc_vu1_ta_on = 1; dc_vu1_init(); memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);
    uint32_t nv = 0, ne = 0, nb = 0;
    for (uint32_t i = 0; i < v.h->nmesh; i++) {
        uint32_t e; ta_stub_reset(); vmc_kick(&v, i, VMC_PATH_VIF); dc_vu1_ta_close(); ta_stub_pool(&e); ne += e;
        nv += v.m[i].nvert; nb += v.m[i].nbatch;
    }
    dc_vu1_report();
#ifdef SB_CMP
    compare(&v);
#endif
    printf("STRIPBENCH: meshes %lu vertices %lu strips %lu entries %lu\n", (unsigned long)v.h->nmesh, (unsigned long)nv, (unsigned long)nb, (unsigned long)ne);
    for (;;) {
        for (uint32_t i = 0; i < v.h->nmesh; i++) {
            ta_stub_reset(); vmc_kick(&v, i, VMC_PATH_VIF); dc_vu1_ta_close();
        }
        sb_upd++;
    }
}
