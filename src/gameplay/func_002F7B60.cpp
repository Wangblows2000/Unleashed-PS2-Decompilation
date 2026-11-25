/*
 * func_002F7B60 -- SLUS_218.46, 0x002F7B60, 144 bytes. Names are placeholders; original source file unknown.
 * If self->unk1C is non-zero: stores the float argument to self->unk28->unk10, calls
 * func_002F7830(self, func_001FA410(a2), a1) with the by-value result bound to a const reference (no copy),
 * then calls func_000DB420(self+0x80, a2) and destroys the returned C_0084A2C0 temporary; returns the
 * func_002F7830 result (0 if unk1C == 0). Frame 0x90.
 * Register-proven: self=$a0, a1, a2, value=$f12. TENTATIVE: 0x40-byte matrix type of the temporary (only
 * the frame layout bounds it), float-vs-int parameter order, names.
 */
#include "common.h"
struct C_0084A2C0 {
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct Mtx2F7B60 { f32 m[4][4]; };
struct Unk2F7B60Sub { u8 unk0[0x10]; f32 unk10; };
struct Unk2F7B60 {
    u8 unk0[0x1C];
    s32 unk1C;
    u8 unk20[0x8];
    Unk2F7B60Sub* unk28;
    u8 unk2C[0x80 - 0x2C];
    u8 unk80[0x10];
};
extern "C" {
Mtx2F7B60 func_001FA410(void* src);
s32 func_002F7830(Unk2F7B60* self, const Mtx2F7B60& mtx, void* arg);
C_0084A2C0 func_000DB420(void* obj, void* arg);
}
extern "C" s32 func_002F7B60(Unk2F7B60* self, void* a1, void* a2, f32 value) {
    if (self->unk1C == 0) {
        return 0;
    }
    self->unk28->unk10 = value;
    s32 r = func_002F7830(self, func_001FA410(a2), a1);
    func_000DB420(self->unk80, a2);
    return r;
}
