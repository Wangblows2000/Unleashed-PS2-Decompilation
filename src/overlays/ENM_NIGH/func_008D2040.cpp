/*
 * func_008D2040 -- PS2ROOT/BIN/ENM_NIGH.BIN, runtime 0x008D2040, 76 bytes (enemy overlay, gameplay).
 * Looks key up in the 8-byte table D_00972CC0 (overlay data); on a hit stores entry i of the int array at
 * +0xC of the object at +0xA7C into +0xA74 and returns; otherwise stores 0. Rotated loop with bnel.
 * Flag evidence: the 8-byte table is addressed with lui/addiu. Declared `u8 D_00972CC0[8]` it becomes
 * $gp-relative at the default -sdatathreshold 8; it matches either with an unsized declaration (used here) or
 * with -sdatathreshold 4. The key is compared unmasked with lbu data, so the parameter is a full int (a u8
 * parameter adds andi 0xFF; checked).
 * Register-proven: this $a0, key $a1. Names/types TENTATIVE.
 */
#include "common.h"
extern "C" u8 D_00972CC0[];
struct UnkEnm8D2040Tbl {
    u8 unk0[0xC];
    s32 unkC[8];
};
struct UnkEnm8D2040 {
    u8 unk0[0xA74];
    s32 unkA74;
    u8 unkA78[4];
    UnkEnm8D2040Tbl* unkA7C;
};
extern "C" void func_008D2040(UnkEnm8D2040* self, s32 key) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (key == D_00972CC0[i]) {
            self->unkA74 = self->unkA7C->unkC[i];
            return;
        }
    }
    self->unkA74 = 0;
}
