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
    printf("STRIPBENCH: meshes %lu vertices %lu strips %lu entries %lu\n", (unsigned long)v.h->nmesh, (unsigned long)nv, (unsigned long)nb, (unsigned long)ne);
    for (;;) {
        for (uint32_t i = 0; i < v.h->nmesh; i++) {
            ta_stub_reset(); vmc_kick(&v, i, VMC_PATH_VIF); dc_vu1_ta_close();
        }
        sb_upd++;
    }
}
