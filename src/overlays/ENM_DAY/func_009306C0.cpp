/*
 * func_009306C0 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x009306C0, 88 bytes (enemy overlay, gameplay).
 * Slot allocator: finds the first of 5 int slots at +0x54 holding -1, stores the slot index there, increments
 * the count at +0x50 and returns the index; returns -1 if all slots are in use. Rotated loop with bnel.
 * Register-proven: this $a0, int return $v0. Names TENTATIVE.
 */
#include "common.h"
struct UnkEnm9306C0 {
    u8 unk0[0x50];
    s32 unk50;
    s32 unk54[5];
};
extern "C" s32 func_009306C0(UnkEnm9306C0* self) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (self->unk54[i] == -1) {
            self->unk54[i] = i;
            self->unk50++;
            break;
        }
    }
    if (i == 5) {
        return -1;
    }
    return i;
}
