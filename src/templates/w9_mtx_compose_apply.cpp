// Family template (TENTATIVE): t = func_@A0@(x, y, z) with (x, y, z) the f32 triple at this+0x1D0;
// func_@A3@(this + 0xC0, func_@A2@(func_@A1@(this + 0x1E0), t)) (0x40-byte matrix-like values); then
// func_@A4@(this + 0xC0, this + 0x1C0). Names UNKNOWN. The declared (never defined) copy constructor makes the
// value class non-POD; without it MW copies the named result instead of constructing it in place.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9M40 {
    u32 unk0[16];
    W9M40() {}
    W9M40(const W9M40& o);
};
struct W9MtxOwner {
    u8 unk0[0xC0];
    u8 unkC0[0x100];
    u8 unk1C0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unk1DC[4];
    u8 unk1E0[0x10];
};
extern "C" {
W9M40 func_@A0@(f32 x, f32 y, f32 z);
W9M40 func_@A1@(void* src);
W9M40 func_@A2@(const W9M40& a, const W9M40& b);
void func_@A3@(void* dst, const W9M40& m);
void func_@A4@(void* dst, void* src);
}
extern "C" void func_@SELF@(W9MtxOwner* self) {
    W9M40 t = func_@A0@(self->x, self->y, self->z);
    func_@A3@(self->unkC0, func_@A2@(func_@A1@(self->unk1E0), t));
    func_@A4@(self->unkC0, self->unk1C0);
}
