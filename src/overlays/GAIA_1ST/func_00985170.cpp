/*
 * func_00985170 -- PS2ROOT/BIN/GAIA_1ST.BIN, runtime 0x00985170, 200 bytes (boss overlay, gameplay).
 * Step counter: increments +0x1068; past 2 it resets it to -1 and returns 0. Otherwise copies the 0x4C-byte
 * table entry unkED8[unk1054] to the stack (MW word-copy loop, 19 iterations), stores entry.unk0[n + extra]
 * to +0xCC, where extra is 1 only when unk1054 != 2, n == 2 and byte +0xFF7 is set, and returns
 * (int)entry.unk10[unk1068] (the counter is reloaded after the float store).
 * `n > 2` gives slti $at + bnez $at; `n >= 3` gives slti $v0 (checked).
 * Register-proven: this $a0, int return $v0. Entry layout beyond the used fields, names TENTATIVE.
 */
#include "common.h"
struct UnkGaia985170Entry {
    f32 unk0[4];
    f32 unk10[15];
};
struct UnkGaia985170 {
    u8 unk0[0xCC];
    f32 unkCC;
    u8 unkD0[0xED8 - 0xD0];
    UnkGaia985170Entry* unkED8;
    u8 unkEDC[0xFF7 - 0xEDC];
    u8 unkFF7;
    u8 unkFF8[0x1054 - 0xFF8];
    s32 unk1054;
    u8 unk1058[0x1068 - 0x1058];
    s32 unk1068;
};
extern "C" s32 func_00985170(UnkGaia985170* self) {
    s32 n = ++self->unk1068;
    if (n > 2) {
        self->unk1068 = -1;
        return 0;
    }
    UnkGaia985170Entry e = self->unkED8[self->unk1054];
    bool extra = false;
    if (self->unk1054 != 2 && n == 2 && self->unkFF7) {
        extra = true;
    }
    self->unkCC = e.unk0[n + extra];
    return (s32)e.unk10[self->unk1068];
}
