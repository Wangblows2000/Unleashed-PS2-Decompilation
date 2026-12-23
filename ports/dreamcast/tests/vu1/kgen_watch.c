/* Every way an UNPACK reaches VU1 data memory must renew the constants' generation (dc_vu1_kgen) when it changes a qword the kernels or the
 * strips keep something of (dc_vu1_native.c kc, dc_vu1_native2.c nk, dc_sd.c sk, dc_strip.c rows).  Host; make -f tests/vu1/sd.mk kgenwatch */
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"
const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
void dc_gif_stream(const uint64_t *p, uint32_t q) { (void)p; (void)q; }
static const uint16_t kept[] = { 218, 219, 220, 730, 731, 1008, 1009, 1010, 1011, 1016, 1017, 1018, 1019, 1020, 1021, 1022, 1023 };
int main(void) {
    static const char *const way[4] = { "vifcode", "vif1_run", "packet", "tag_unpack" };
    static uint32_t w[8] __attribute__((aligned(16)));
    int bad = 0; uint32_t cl = 4, wl = 4, seed = 1; unsigned a = 0, b = 0, c = 0;
    dc_vu1_init(); w[0] = 0x01000404u; dc_vu1_vif1_run(w, 4, &a, &b, &c, &cl, &wl);
    for (int k = 0; k < 4; k++) for (unsigned i = 0; i < sizeof kept / sizeof *kept; i++) {
        const uint32_t at = kept[i], code = 0x6C010000u | at, g = dc_vu1_kgen;
        w[0] = 0x01000404u; w[1] = w[2] = 0; w[3] = code; for (int j = 0; j < 4; j++) w[4 + j] = 0x3F000000u + seed++;
        if (k == 0) dc_vu1_vifcode(code, w + 4, 4);
        else if (k == 1) dc_vu1_vif1_run(w, 8, &a, &b, &c, &cl, &wl);
        else if (k == 2) { if (dc_vu1_packet(w, 2, &cl, &wl) != DC_PKT_CONST) { printf("KGEN: %s not taken\n", way[k]); bad++; } }
        else if (!dc_vu1_tag_unpack(code, w + 4, 1)) { printf("KGEN: %s not taken\n", way[k]); bad++; }
        if (memcmp(dc_vu1.mem[at].u, w + 4, 16)) { printf("KGEN: %s qword %u not written\n", way[k], (unsigned)at); bad++; }
        if (dc_vu1_kgen == g) { printf("KGEN: %s to qword %u: generation kept\n", way[k], (unsigned)at); bad++; }
    }
    printf("KGEN: %s, %d faults\n", bad ? "FAIL" : "PASS", bad); return bad != 0;
}
