/*
 * func_009873F0 -- PS2ROOT/BIN/BEETLE.BIN, runtime 0x009873F0, 64 bytes (boss overlay, gameplay).
 * For each of 14 object pointers at +0xA4C: if set, OR bit 0 into its 16-bit field at +4 and clear the slot.
 * Names/types TENTATIVE.
 */
#include "common.h"
struct UnkBeetleChild {
    u8 unk0[4];
    u16 unk4;
};
struct UnkBeetle9873F0 {
    u8 unk0[0xA4C];
    UnkBeetleChild* unkA4C[14];
};
extern "C" void func_009873F0(UnkBeetle9873F0* self) {
    s32 i;
    for (i = 0; i < 14; i++) {
        if (self->unkA4C[i] != 0) {
            self->unkA4C[i]->unk4 |= 1;
            self->unkA4C[i] = 0;
        }
    }
}
