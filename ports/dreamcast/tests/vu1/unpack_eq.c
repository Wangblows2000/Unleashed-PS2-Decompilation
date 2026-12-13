/* UNPACK regression: random STCYCL / STMOD / STMASK / ROW / COL / UNPACK sequences through dc_vu1_vifcode, VU1 and VU0
 * data memory hashed after every command.  TEST ONLY.  Build against two dc_vu1.c versions and diff the outputs:
 *   cc -O1 -w -INEW -Isrc/platform tests/vu1/unpack_eq.c NEW/dc_vu1.c -lm -o build-vu1/unpack_eq                    (new)
 *   cc -O1 -w -IOLD -Isrc/platform tests/vu1/unpack_eq.c OLD/dc_vu1.c -lm -o build-vu1/unpack_eq_old                (old)
 *   build-vu1/unpack_eq > a.txt; build-vu1/unpack_eq_old > b.txt; cmp a.txt b.txt
 * -DUNPACK_EQ_SUM=N: N commands, one "UNPACK_EQ" line with a hash of all the per-command lines (SH-4 build, whose
 * FMOV.D copy paths the host build does not have: kos-cc ... -o build-vu1/unpack_eq.elf, run in flycast, compare the
 * line with the host build's).  The source is 8-byte aligned or 4 bytes off at random (both copy paths). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"

void dc_gif_stream(const uint64_t *p, uint32_t qwc) { (void)p; (void)qwc; }
const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;     /* no programs: UNPACK only */
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
const dc_vu1_prog_t dc_vu1_progs[1]; const unsigned dc_vu1_nprogs = 0;
extern dc_vq_t dc_vu0_data[256];
int dc_vu0_vifcode(uint32_t code, const uint32_t *data, uint32_t avail);

static uint32_t rs = 12345;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t fnv(const void *p, size_t n) {
    const uint8_t *b = p; uint32_t h = 2166136261u;
    while (n--) h = (h ^ *b++) * 16777619u;
    return h;
}

int main(int argc, char **argv) {
#ifdef UNPACK_EQ_SUM
    int iters = UNPACK_EQ_SUM; uint32_t sum = 2166136261u; (void)argc; (void)argv;
#else
    int iters = argc > 1 ? atoi(argv[1]) : 200000;
#endif
    static uint32_t data_[1104] __attribute__((aligned(16)));
    dc_vu1_init();
    for (int it = 0; it < iters; it++) {
        uint32_t *const data = data_ + (rnd() & 1);
        for (int k = 0; k < 1100; k++) data[k] = rnd();
        int vu0 = (rnd() & 7) == 0;
        int (*vif)(uint32_t, const uint32_t *, uint32_t) = vu0 ? dc_vu0_vifcode : dc_vu1_vifcode;
        uint32_t r = rnd() % 16, code;
        if (r == 0) code = 0x01000000u | (rnd() % 6) | ((rnd() % 6) << 8);            /* STCYCL cl, wl (0-5) */
        else if (r == 1) code = 0x05000000u | ((rnd() & 7) == 0 ? rnd() % 3 : 0);     /* STMOD, mostly 0 */
        else if (r == 2) { code = 0x20000000u; if (rnd() & 1) data[0] = 0; }           /* STMASK (half of them 0) */
        else if (r == 3) code = 0x30000000u;                                          /* STROW */
        else if (r == 4) code = 0x31000000u;                                          /* STCOL */
        else if (r == 5) code = 0x03000000u | (rnd() & 0x3FF);                        /* BASE */
        else if (r == 6) code = 0x02000000u | (rnd() & 0x3FF);                        /* OFFSET */
        else {                                                                        /* UNPACK */
            uint32_t cmd = 0x60 | (rnd() & 0x1F);
            if ((cmd & 3) == 3 && (cmd & 0x0C) != 0x0C) cmd = (cmd & ~3u) | 2;        /* vl=3 is defined only for V4-5 */
            if ((rnd() & 3) && (cmd & 0x10)) cmd &= ~0x10u;                           /* mostly unmasked */
            code = (cmd << 24) | ((rnd() % 40) << 16) | (rnd() & 0xFFFF);
        }
        uint32_t avail = rnd() % 4 == 0 ? rnd() % 60 : 1000;                          /* sometimes short data */
        int w = vif(code, data, avail);
#ifdef UNPACK_EQ_SUM
        const uint32_t l[7] = { (uint32_t)it, code, (uint32_t)w, fnv(dc_vu1.mem, sizeof dc_vu1.mem), fnv(dc_vu0_data, sizeof dc_vu0_data),
                                dc_vu1_stats.unpack, (uint32_t)dc_vu1_kgen };
        sum = (sum ^ fnv(l, sizeof l)) * 16777619u;
    }
    printf("UNPACK_EQ %d %08lx\n", iters, (unsigned long)sum);
#else
        printf("%d %08x %d %08x %08x %u %u\n", it, code, w, fnv(dc_vu1.mem, sizeof dc_vu1.mem), fnv(dc_vu0_data, sizeof dc_vu0_data),
               dc_vu1_stats.unpack, (unsigned)dc_vu1_kgen);
    }
#endif
    return 0;
}
