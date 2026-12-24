/* Host check of src/platform/dc_padlatch.h: random button movements per vblank, reads every 1..12 vblanks. */
#include <stdio.h>
#include <stdlib.h>
#include "dc_padlatch.h"
#define CHK(c, m) do { if (!(c)) { printf("test_padlatch: FAIL %s\n", m); return 1; } } while (0)
int main(void) {
    srand(7);
    for (int run = 0; run < 2000; run++) {
        dc_padlatch_t l = {0};
        uint16_t cur = 0, out = 0, told = 0, moved = 0;
        const int gap = 1 + run % 12;
        for (int r = 0; r < 200; r++) {
            for (int v = 0; v < gap; v++) {
                if (rand() % 3 == 0) cur ^= (uint16_t)(1u << rand() % 16);
                out = dc_padlatch_tick(&l, cur);
                moved |= cur ^ told;
                if (gap == 1) CHK(out == cur, "read every vblank is not the pad");
            }
            CHK(out == (uint16_t)(told ^ moved), "a movement is lost or invented");
            if (gap > 1 && r % 5 == 4) {                  /* a vblank between the frame read and the note of the read */
                const uint16_t got = out, x = (uint16_t)(1u << rand() % 16);
                dc_padlatch_tick(&l, cur ^ x);
                dc_padlatch_read(&l, got);
                moved = (uint16_t)((cur ^ x ^ told) & ~(got ^ told));
                told = got;
                out = dc_padlatch_tick(&l, cur);
                moved |= cur ^ told;
                CHK(out == (uint16_t)(told ^ moved), "a movement after the frame is lost");
            } else { dc_padlatch_read(&l, out); told = out; moved = 0; }
        }
        dc_padlatch_tick(&l, cur); dc_padlatch_read(&l, (uint16_t)(dc_padlatch_tick(&l, cur)));
        out = dc_padlatch_tick(&l, cur); dc_padlatch_read(&l, out);
        CHK(dc_padlatch_tick(&l, cur) == cur, "a button at rest does not settle on the pad");
    }
    {   /* a tap in a load without reads is forgotten, a button still held is not */
        dc_padlatch_t l = {0}; uint16_t o = 0;
        dc_padlatch_tick(&l, 8);
        for (int i = 0; i < 200; i++) o = dc_padlatch_tick(&l, i > 100 ? 4 : 0);
        CHK(o == 4, "a tap long before the read is reported");
    }
    printf("test_padlatch: PASS\n");
    return 0;
}
