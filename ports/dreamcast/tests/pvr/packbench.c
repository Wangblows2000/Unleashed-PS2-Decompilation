/* SH-4 cost of the list streaming code of src/pvr/gs_pvr.c on pools of the game (tests/pvr/packbench.sh): each round copies a
 * pool into ta_pool and runs ta_pack and the pointer estimate over it, as strm_send / opb_ok do. */
#include <kos.h>
#include <string.h>
#include "pvr_ta.h"
uint8_t ta_pool[TA_POOL_ENTRIES * 32] __attribute__((aligned(32)));
uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS];
uint32_t *ta_wp[TA_NLISTS], *ta_we[TA_NLISTS], ta_cnt[TA_NLISTS], ta_used, ta_peak, ta_nfree, ta_ovf;
#include "pool.inc"
#include "pack.inc"
extern const uint32_t pb_data[], pb_end[];   /* per pool: entries, then 32 bytes each (first word: count, rest of the line 0) */
volatile uint32_t pb_upd; uint32_t pb_n;
__attribute__((noinline)) uint32_t pb_pack(ta_seg_t *s) { return ta_pack(0, s, 1, 640, 448); }
__attribute__((noinline)) uint32_t pb_est(uint32_t n) { return ta_opb_est(0, 0, n, TA_OPB_RUN); }
int main(void) {
    for (int i = 0; i < (int)TA_NCHUNKS; i++) ta_chunk[0][i] = (uint16_t)i;
    for (int r = 0; r < 100000; r++) {
        uint32_t in = 0, out = 0, b = 0, p = 0, k = 0;
        for (const uint32_t *d = pb_data; d < pb_end; k++) {
            const uint32_t n = d[0];
            memcpy(ta_pool, d + 8, 32 * n); d += 8 + 8 * n;
            memset(ta_opb_pool, 0, sizeof ta_opb_pool);
            p += pb_est(n);
            ta_seg_t s = { .e = { n } };
            b += pb_pack(&s); in += n; out += s.e[0];
            dcache_purge_range((uintptr_t)ta_pool, sizeof ta_pool);
        }
        if (r < 2) printf("PACKBENCH: pools %lu entries %lu kept %lu stored %lu pointers %lu\n", (unsigned long)k, (unsigned long)in, (unsigned long)out, (unsigned long)b, (unsigned long)p);
        pb_upd++;
    }
    return 0;
}
