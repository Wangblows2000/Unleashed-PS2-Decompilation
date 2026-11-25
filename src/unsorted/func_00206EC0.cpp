/*
 * func_00206EC0 -- SLUS_218.46, 0x00206EC0, 124 bytes. Names are placeholders; original source file unknown.
 * Calls func_000DB420 on the member at +0x70, which returns a C_0084A2C0 by value (hidden return pointer
 * in $a0); the discarded temporary is destroyed inline (its vptr at +0xC is reset). Then stores two ints
 * and two floats. EABI passes floats in $f12/$f13 independently of $a0-$a3, so the relative order of
 * float and int parameters in the original signature cannot be recovered from this code (TENTATIVE order).
 */
#include "common.h"

struct C_0084A2C0 {
    u8 unk0[0xC];
    virtual ~C_0084A2C0() {}
};

extern "C" C_0084A2C0 func_000DB420(void* obj, s32 arg);

struct Unk206EC0 {
    u8 unk0[0x70];
    u8 unk70[0x10];
    s32 unk80;
    f32 unk84;
    f32 unk88;
    s32 unk8C;
};

extern "C" void func_00206EC0(Unk206EC0* self, s32 a1, s32 a2, s32 a3, f32 f0, f32 f1) {
    func_000DB420(self->unk70, a1);
    self->unk80 = a2;
    self->unk84 = f0;
    self->unk88 = f1;
    self->unk8C = a3;
}
