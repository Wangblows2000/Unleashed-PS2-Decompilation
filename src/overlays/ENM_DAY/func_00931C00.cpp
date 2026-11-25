/*
 * func_00931C00 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x00931C00, 108 bytes (enemy overlay, gameplay).
 * Stores arg1 at +0xA7C and, if the flag at +0x9D8 is set, copies it to +0xA60 of both parts at +0xAD0[0..1];
 * if the flag at +0x9DC is set, copies it to +0xA20 of both parts at +0xAD8[0..1]. The value is reloaded from
 * +0xA7C on every iteration (possible aliasing through the part pointers).
 * Register-proven: this $a0, value $a1. Names/types TENTATIVE.
 */
#include "common.h"
struct UnkEnm931C00PartA {
    u8 unk0[0xA60];
    s32 unkA60;
};
struct UnkEnm931C00PartB {
    u8 unk0[0xA20];
    s32 unkA20;
};
struct UnkEnm931C00 {
    u8 unk0[0x9D8];
    s32 unk9D8;
    s32 unk9DC;
    u8 unk9E0[0xA7C - 0x9E0];
    s32 unkA7C;
    u8 unkA80[0xAD0 - 0xA80];
    UnkEnm931C00PartA* unkAD0[2];
    UnkEnm931C00PartB* unkAD8[2];
};
extern "C" void func_00931C00(UnkEnm931C00* self, s32 value) {
    u32 i;
    self->unkA7C = value;
    if (self->unk9D8 != 0) {
        for (i = 0; i < 2; i++) {
            self->unkAD0[i]->unkA60 = self->unkA7C;
        }
    }
    if (self->unk9DC != 0) {
        for (i = 0; i < 2; i++) {
            self->unkAD8[i]->unkA20 = self->unkA7C;
        }
    }
}
