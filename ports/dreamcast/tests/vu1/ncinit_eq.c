/* The no-clip programs' native init (dc_vu1_native2.c nc_init) == the translated one (build-vu1/gen, pc 0): registers,
 * TPC, VU memory and the kicked packet, random constants (normal, 0, -0).  TEST ONLY, host; from the port root:
 *   gcc -O1 -ffp-contract=off -frounding-math -w -Isrc/platform -DDC_VU1_NO_TRACE tests/vu1/ncinit_eq.c src/platform/dc_vu1_native2.c \
 *     build-vu1/obj/vu1_gen_0[367].o -lm -o build-vu1/ncinit_eq && build-vu1/ncinit_eq */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
static uint32_t k_n, k_a, k_r;                    /* kicks: address, VF18 / VI1 as they are */
void dc_vu1_xgkick(dc_vu1_t *v, uint32_t addr) { k_n++; k_a = addr; (void)k_r; (void)v; }
uint32_t dc_vu1_kgen; void (*dc_vu1_tail)(dc_vu1_t *v);
uint16_t dc_vu1_cur_prog; dc_vu1_t dc_vu1; int dc_vu1_ta_on; uint32_t dc_vu1_run_fpscr, dc_vu1_in_run;
dc_vu1n_sph_key_t dc_vu1n_sph_key; void dc_vu1n_sph_set(const float L[3][4], const float *g) { (void)L; (void)g; }
struct { uint32_t x[64]; } dc_sd_stats;
#define P(k) int vu1c_##k(dc_vu1_t *v, uint32_t pc); int dc_vu1n_##k(dc_vu1_t *v, uint32_t pc);
P(6acba9e3) P(c515657b) P(db955cfa) P(fa46111f)
int main(void) {
    static dc_vu1_t a, b;
    int (*const f[4][2])(dc_vu1_t *, uint32_t) = { { vu1c_6acba9e3, dc_vu1n_6acba9e3 }, { vu1c_c515657b, dc_vu1n_c515657b },
                                                   { vu1c_db955cfa, dc_vu1n_db955cfa }, { vu1c_fa46111f, dc_vu1n_fa46111f } };
    unsigned bad = 0;
    for (int t = 0; t < 20000; t++) {
        float *w = (float *)&a;
        for (size_t i = 0; i < sizeof a / 4; i++) {
            const int r = rand();
            w[i] = r % 9 == 0 ? 0.0f : r % 9 == 1 ? -0.0f : ((r & 0xFFFF) - 32768) * 0.013f * ((r >> 20) % 7 ? 1.0f : 1e-6f);
        }
        a.vi[0] = 0; for (int i = 1; i < 16; i++) a.vi[i] = rand() & 0xFFFF;
        a.vf[0][0] = a.vf[0][1] = a.vf[0][2] = 0.0f; a.vf[0][3] = 1.0f; a.tpc = 0;
        memcpy(&b, &a, sizeof a);
        k_n = 0; const int ra = f[t & 3][0](&a, 0); const uint32_t na = k_n, aa = k_a;
        k_n = 0; const int rb = f[t & 3][1](&b, 0);
        if (ra != rb || na != k_n || aa != k_a || memcmp(&a, &b, sizeof a)) {
            if (!bad++) for (size_t i = 0; i < sizeof a / 4; i++) if (((uint32_t *)&a)[i] != ((uint32_t *)&b)[i]) { printf("word %zu: %08x %08x\n", i, ((uint32_t *)&a)[i], ((uint32_t *)&b)[i]); }
        }
    }
    printf("ncinit_eq: 20000 inits, %u differing\n", bad);
    return bad != 0;
}
