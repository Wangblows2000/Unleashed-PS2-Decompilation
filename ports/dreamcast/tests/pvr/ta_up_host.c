/* ta_up (src/pvr/pvr_ta.h: a list's entries move up over a gap) against one entry at a time, over scattered chunks.
 * port root: sh tests/pvr/ta_up_host.sh (the function is cut out of the header; -DBAD: a control, must fail) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
enum { TA_CHUNK_SHIFT = 7, TA_CHUNK = 1 << TA_CHUNK_SHIFT };
extern uint8_t ta_pool[]; extern uint16_t ta_chunk[3][512];
#include "ta_up.h"
enum { NC = 12 };
uint8_t ta_pool[(NC + 1) * TA_CHUNK * 32] __attribute__((aligned(32))); uint16_t ta_chunk[3][512];
int main(void) {
    static uint32_t a[NC * TA_CHUNK][8]; const int l = 2; unsigned moved = 0;
    srand(3);
    for (int r = 0; r < 4000; r++) {
        for (int i = 0; i < NC; i++) ta_chunk[l][i] = i;
        for (int i = NC - 1; i > 0; i--) { const int j = rand() % (i + 1); const uint16_t c = ta_chunk[l][i]; ta_chunk[l][i] = ta_chunk[l][j]; ta_chunk[l][j] = c; }
        for (int i = 0; i < NC * TA_CHUNK; i++) { for (int k = 0; k < 8; k++) a[i][k] = (uint32_t)i << 8 | k; memcpy(ta_entry(l, i), a[i], 32); }
        const uint32_t t = 1 + rand() % (NC * TA_CHUNK), up = 1 + rand() % (rand() % 4 ? 304 : 3), e = rand() % t;
        for (uint32_t i = e; i + up < t; i++, moved++) memcpy(a[i], a[i + up], 32);
#ifdef BAD
        ta_up(l, e, up, t - 1);
#else
        ta_up(l, e, up, t);
#endif
        for (int i = 0; i < NC * TA_CHUNK; i++) if (memcmp(ta_entry(l, i), a[i], 32)) { printf("ta_up: run %d (e %u up %u t %u): entry %d differs\n", r, e, up, t, i); return 1; }
    }
    printf("ta_up: 4000 runs, %u entries moved: same\n", moved);
    return 0;
}
