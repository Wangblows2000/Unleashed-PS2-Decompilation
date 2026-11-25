/*
 * func_008D48D0 -- PS2ROOT/BIN/ENM_NIGH.BIN, runtime 0x008D48D0, 64 bytes (enemy overlay, gameplay).
 * Member-function shape: $a0 (this) unused; returns false if arg1 occurs in the 5-entry int array D_00972D00
 * (overlay data), true otherwise. The 20-byte array is addressed with lui/addiu, not $gp: evidence that
 * -sdatathreshold < 20 (experiment X15). Names/types TENTATIVE.
 */
#include "common.h"
extern "C" s32 D_00972D00[5];
extern "C" bool func_008D48D0(void* self, s32 value) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_00972D00[i] == value) {
            return false;
        }
    }
    return true;
}
