/*
 * func_008D47B0 -- PS2ROOT/BIN/ENM_NIGH.BIN, runtime 0x008D47B0, 100 bytes (enemy overlay, gameplay).
 * For each of the unkA84 elements (0x80 bytes each) of the array at +0xA80, calls the element's virtual slot 1
 * (vtable +0xC; the element's vptr is at +0x60) with (0, &stack_buffer, this). The 64-byte stack buffer
 * (sp+0x30 in a 0x70 frame) is not initialised here; it is modelled as a 4x4 float matrix (TENTATIVE).
 * Loop is rotated (jump to the test) and the array pointer is reloaded in the bnel delay slot.
 * Register-proven: this $a0, virtual-call arguments. Names/types TENTATIVE.
 */
#include "common.h"
struct UnkMtx44 {
    f32 m[4][4];
};
struct UnkEnm8D47B0;
struct UnkEnm8D47B0Elem {
    u8 unk0[0x60];
    virtual void unk_v0();
    virtual void unk_vC(s32 a, UnkMtx44* m, UnkEnm8D47B0* owner);
    u8 unk64[0x80 - 0x64];
};
struct UnkEnm8D47B0 {
    u8 unk0[0xA80];
    UnkEnm8D47B0Elem* unkA80;
    s32 unkA84;
};
extern "C" void func_008D47B0(UnkEnm8D47B0* self) {
    UnkMtx44 m;
    s32 i;
    for (i = 0; i < self->unkA84; i++) {
        self->unkA80[i].unk_vC(0, &m, self);
    }
}
