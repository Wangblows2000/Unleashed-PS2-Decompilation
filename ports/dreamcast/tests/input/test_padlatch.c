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
    {   /* triggers: one press from 0x40, held down to 0x30, released below; noise on either threshold is no movement */
        dc_padlatch_t l = {0}; int on = 0, edges = 0;
        for (int v = 0; v < 256; v++) CHK(dc_padtrig(0, (uint8_t)v) == (v >= 0x40) && dc_padtrig(1, (uint8_t)v) == (v >= 0x30), "trigger thresholds");
        for (int i = 0; i < 4000; i++) {
            const int rest = i < 1000 ? 0 : i < 2000 ? 0x40 : i < 3000 ? 0x37 : 0x20;   /* rests there, +-3 of noise */
            const int v = rest + (rest ? rand() % 7 - 3 : 0), was = l.told;
            on = dc_padtrig(on, (uint8_t)v);
            if (on) CHK(dc_padtrig_press((uint8_t)v) >= 1, "pressed with pressure 0");
            const uint16_t out = dc_padlatch_tick(&l, (uint16_t)on);
            if (i % 3 == 2) { dc_padlatch_read(&l, out); edges += l.told != was; }
        }
        CHK(edges == 2, "a trigger resting on the threshold presses again and again");
        CHK(dc_padtrig_press(0x40) == 1 && dc_padtrig_press(128) == 0x56 && dc_padtrig_press(255) == 255, "trigger pressure");
    }
    printf("test_padlatch: PASS\n");
    return 0;
}
