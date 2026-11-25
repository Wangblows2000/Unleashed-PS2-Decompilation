// Family template: constructor of a class with two vtable pointers (+0x1C primary, +0x48 secondary: multiple
// inheritance), written out as a plain function because the vtable and constructor naming conventions cannot both
// verify: g = D_@A0@ (read once); base constructor func_@A1@(this, a, g); vptrs D_@A2@ / D_@A3@; this->unk0 = g;
// returns this. Interpretation TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A0@[];
extern "C" u8 D_@A2@[];
extern "C" u8 D_@A3@[];
extern "C" void func_@A1@(u8* self, void* a, u32 g);
extern "C" u8* func_@SELF@(u8* self, void* a) {
    u32 g = D_@A0@[0];
    func_@A1@(self, a, g);
    *(void**)(self + 0x1C) = D_@A2@;
    *(void**)(self + 0x48) = D_@A3@;
    *(u32*)self = g;
    return self;
}
