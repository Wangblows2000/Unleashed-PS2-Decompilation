/*
 * func_00909710 -- PS2ROOT/BIN/ENM_NIGH.BIN, runtime 0x00909710, 124 bytes (enemy overlay, gameplay).
 * Gets a target from func_00909790, adds func_009097D0(this, current +0xD80, target, arg2) to the int at
 * +0xD80 (reloaded after the call), calls func_00909820(this), then scales the floats at +0xCF0/+0xCF8 by the
 * float argument into +0xD00/+0xD08 (scale kept in $f20 across the calls).
 * Register-proven: this $a0, arg2 $a2 (saved in $s0), scale $f12; $a1 is never read here. Whether
 * func_00909790 takes more than `this` (the incoming $a1/$a2/$f12 are still live at its call) is UNKNOWN; it is
 * declared with one parameter. Names TENTATIVE.
 */
#include "common.h"
struct UnkEnm909710 {
    u8 unk0[0xCF0];
    f32 unkCF0;
    u8 unkCF4[4];
    f32 unkCF8;
    u8 unkCFC[0xD00 - 0xCFC];
    f32 unkD00;
    u8 unkD04[4];
    f32 unkD08;
    u8 unkD0C[0xD80 - 0xD0C];
    s32 unkD80;
};
extern "C" s32 func_00909790(UnkEnm909710* self);
extern "C" s32 func_009097D0(UnkEnm909710* self, s32 cur, s32 target, s32 arg);
extern "C" void func_00909820(UnkEnm909710* self);
extern "C" void func_00909710(UnkEnm909710* self, s32 unused, s32 arg, f32 scale) {
    s32 target = func_00909790(self);
    self->unkD80 += func_009097D0(self, self->unkD80, target, arg);
    func_00909820(self);
    self->unkD00 = self->unkCF0 * scale;
    self->unkD08 = self->unkCF8 * scale;
}
