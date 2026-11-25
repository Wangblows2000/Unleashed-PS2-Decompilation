/*
 * func_002C3EF0 -- SLUS_218.46, 0x002C3EF0, 168 bytes. Names are placeholders; original source file unknown.
 * Scales arg1 by func_000E6890(&D_0087C320) / 30 (clamped to >= 1) and stores it; optionally calls the
 * 21st virtual function (vtable +0x58, vptr at +8) of the object returned by func_002C3480.
 * Compiler evidence: matches only at -O3/-O4 without ,p (constant division stays a hardware div).
 */
#include "common.h"

struct UnkVirt2C3EF0 {
    u8 unk0[8];
    virtual void unk_v00(); virtual void unk_v01(); virtual void unk_v02(); virtual void unk_v03();
    virtual void unk_v04(); virtual void unk_v05(); virtual void unk_v06(); virtual void unk_v07();
    virtual void unk_v08(); virtual void unk_v09(); virtual void unk_v10(); virtual void unk_v11();
    virtual void unk_v12(); virtual void unk_v13(); virtual void unk_v14(); virtual void unk_v15();
    virtual void unk_v16(); virtual void unk_v17(); virtual void unk_v18(); virtual void unk_v19();
    virtual void unk_v20(s8 arg);
};

struct Unk2C3EF0 {
    u8 unk0[0x20];
    s8 unk20;
    u8 unk21[0x44 - 0x21];
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
};

extern "C" {
extern u8 D_0087C320[];
s32 func_000E6890(void* obj);
UnkVirt2C3EF0* func_002C3480(Unk2C3EF0* self);
}

extern "C" void func_002C3EF0(Unk2C3EF0* self, s32 arg1) {
    arg1 = (arg1 * func_000E6890(D_0087C320)) / 30;
    if (arg1 <= 0) {
        arg1 = 1;
    }
    if (self->unk54 != 0) {
        self->unk48 = self->unk44;
        self->unk4C = arg1;
        self->unk50 = arg1;
        if (self->unk58 != 0) {
            UnkVirt2C3EF0* obj = func_002C3480(self);
            if (obj != 0) {
                obj->unk_v20(self->unk20);
            }
        }
        self->unk5C = 6;
    }
}
