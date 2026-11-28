// Family template: constructor with two vtable pointers (+0x1C, +0x48), plain function: base constructor func_@A0@(this);
// vptrs D_@A1@ / D_@A2@; word +@N0@ = 0; this->unk0 = D_@A3@ ($gp word); func_@A5@(this, temporary C_00866548 built
// by func_@A4@(&tmp, this+@N1@)); func_@A6@(this+@N2@, @N3@, 0, 0). Returns this. TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A1@[];
extern "C" u8 D_@A2@[];
extern "C" u32 D_@A3@;
extern "C" void func_@A4@(void* self, void* src);
struct C_00866548 {
    f32 x;
    f32 y;
    f32 z;
    C_00866548(void* src) { func_@A4@(this, src); }
    virtual ~C_00866548() {}
};
extern "C" void func_@A0@(u8* self);
extern "C" void func_@A5@(void* self, const C_00866548& v);
extern "C" void func_@A6@(void* p, s32 a, s32 b, s32 c);
extern "C" u8* func_@SELF@(u8* self) {
    func_@A0@(self);
    *(void**)(self + 0x1C) = D_@A1@;
    *(void**)(self + 0x48) = D_@A2@;
    *(u32*)(self + @N0@) = 0;
    *(u32*)self = D_@A3@;
    func_@A5@(self, C_00866548(self + @N1@));
    func_@A6@(self + @N2@, @N3@, 0, 0);
    return self;
}
