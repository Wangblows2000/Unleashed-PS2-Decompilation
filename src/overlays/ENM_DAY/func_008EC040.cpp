/*
 * func_008EC040 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x008EC040, 92 bytes (enemy overlay, gameplay: MoleCannon).
 * Builds a local int array {0, 1, 2, 3, 4} (initialiser in .data at 0x0093BCB0, copied with a lw/sw count-down
 * loop) and passes it with count 5 and the name "MoleCannon" (0x0093EE58) to virtual slot 35 (vtable +0x94,
 * vptr at +0x1C), forwarding arg1. The fifth int argument travels in $t0 (EABI).
 * Register-proven: this $a0, arg $a1 passed through, call arguments. Purpose of the slot and names TENTATIVE.
 */
#include "common.h"
#define VPAD4(n) virtual void unk_v##n##_0(); virtual void unk_v##n##_1(); virtual void unk_v##n##_2(); virtual void unk_v##n##_3();
struct UnkEnm8EC040 {
    u8 unk0[0x1C];
    VPAD4(0) VPAD4(1) VPAD4(2) VPAD4(3) VPAD4(4) VPAD4(5) VPAD4(6) VPAD4(7)
    virtual void unk_v32();
    virtual void unk_v33();
    virtual void unk_v34();
    virtual void unk_v94(s32 arg, s32* ids, s32 count, const char* name);
};
extern "C" void func_008EC040(UnkEnm8EC040* self, s32 arg) {
    s32 ids[5] = {0, 1, 2, 3, 4};
    self->unk_v94(arg, ids, 5, "MoleCannon");
}
