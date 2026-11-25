/*
 * func_008D59C0 -- PS2ROOT/BIN/ENM_NIGH.BIN, runtime 0x008D59C0, 56 bytes (enemy overlay, gameplay).
 * Scans 4 int slots for the value 0x15 and replaces the first one found with arg1. MW rotates the loop
 * (jumps to the test first) and uses branch-likely for the increment. Names/types TENTATIVE.
 */
#include "common.h"
extern "C" void func_008D59C0(s32* slots, s32 value) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (slots[i] == 0x15) {
            slots[i] = value;
            break;
        }
    }
}
