/*
 * func_008D5970 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x008D5970, 128 bytes (enemy overlay, gameplay).
 * Range check: calls main-executable func_001F9500 on the vectors at +0xAB0 and +0x520 (float result in $f0,
 * compared against the squared radius at +0x9E4), requires the flag at +0xA1C, and checks that the y of +0xAB0
 * lies within +-(+0x9E8) of the y of +0x520. Returns true only if all hold.
 * Register-proven: this in $a0; func_001F9500 takes two pointers and returns a float; bool/int return in $v0.
 * That func_001F9500 is a (squared, horizontal) distance and that the fields are vectors is TENTATIVE.
 */
#include "common.h"
struct UnkVec3 {
    f32 x, y, z;
};
extern "C" f32 func_001F9500(UnkVec3* a, UnkVec3* b);
struct UnkEnm8D5970 {
    u8 unk0[0x520];
    UnkVec3 unk520;
    u8 unk52C[0x9E4 - 0x52C];
    f32 unk9E4;
    f32 unk9E8;
    u8 unk9EC[0xA1C - 0x9EC];
    s32 unkA1C;
    u8 unkA20[0xAB0 - 0xA20];
    UnkVec3 unkAB0;
};
extern "C" bool func_008D5970(UnkEnm8D5970* self) {
    f32 dist = func_001F9500(&self->unkAB0, &self->unk520);
    f32 range = self->unk9E4 * self->unk9E4;
    f32 height = self->unk9E8;
    if (self->unkA1C != 0 && dist <= range) {
        if (self->unkAB0.y >= self->unk520.y - height && self->unkAB0.y <= self->unk520.y + height) {
            return true;
        }
    }
    return false;
}
