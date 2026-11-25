/*
 * func_00994690 -- PS2ROOT/BIN/DRAGOON.BIN, runtime 0x00994690, 184 bytes (boss overlay, gameplay).
 * State setter: for new state 2 it starts effect/sound 0xC6 at +0x30 through func_00985ED0 (six float zeros and
 * 1.0 in $f12-$f18); otherwise, unless the old state at +0x20 was 2, it stops 0xC6 through func_009860B0. Stores
 * the state; if the float argument is positive, arms a timer (+0x8C = 1, +0x70 = 0, +0x74 = time).
 * `0.0f < time` gives c.lt.s + bc1f; `time > 0.0f` gives c.le.s + bc1t (checked).
 * Register-proven: this $a0, state $a1, time $f12. The relative order of int and float parameters of
 * func_00985ED0 is not recoverable (EABI); names/types TENTATIVE.
 */
#include "common.h"
extern "C" void func_00985ED0(void* a, s32 id, void* pos, s32 flag, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);
extern "C" void func_009860B0(void* a, s32 id);
struct UnkDrg994690 {
    u8 unk0[0x18];
    void* unk18;
    u8 unk1C[4];
    s32 unk20;
    u8 unk24[0x30 - 0x24];
    u8 unk30[0x70 - 0x30];
    f32 unk70;
    f32 unk74;
    u8 unk78[0x8C - 0x78];
    s32 unk8C;
};
extern "C" void func_00994690(UnkDrg994690* self, s32 state, f32 time) {
    if (state == 2) {
        func_00985ED0(self->unk18, 0xC6, self->unk30, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    } else if (self->unk20 != 2) {
        func_009860B0(self->unk18, 0xC6);
    }
    self->unk20 = state;
    if (0.0f < time) {
        self->unk8C = 1;
        self->unk70 = 0.0f;
        self->unk74 = time;
    }
}
