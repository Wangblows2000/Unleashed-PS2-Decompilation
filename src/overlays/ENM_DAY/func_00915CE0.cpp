/*
 * func_00915CE0 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x00915CE0, 76 bytes (enemy overlay, gameplay).
 * For each of 4 object pointers at +0xBC0: if set and the object's int at +0x618 is non-zero, OR bit 0 into
 * its 16-bit field at +4 and clear the slot. Names/types TENTATIVE.
 */
#include "common.h"
struct UnkEnmChild915CE0 {
    u8 unk0[4];
    u16 unk4;
    u8 unk6[0x618 - 6];
    s32 unk618;
};
struct UnkEnm915CE0 {
    u8 unk0[0xBC0];
    UnkEnmChild915CE0* unkBC0[4];
};
extern "C" void func_00915CE0(UnkEnm915CE0* self) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (self->unkBC0[i] != 0 && self->unkBC0[i]->unk618 != 0) {
            self->unkBC0[i]->unk4 |= 1;
            self->unkBC0[i] = 0;
        }
    }
}
