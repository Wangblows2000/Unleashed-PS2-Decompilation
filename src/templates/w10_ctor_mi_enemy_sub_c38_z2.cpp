// Family template: enemy constructor with two vtable pointers (+0x1C, +0x48), written out as a plain function
// (see w10_ctor_mi_vptr1c48_word0): g = D_@A0@ (read once); base constructor func_@A1@(this, a, g); vptrs
// D_@A2@ / D_@A3@; byte at +0xC30 = 0; embedded handler at +0xC38 built by func_@A4@(sub) then given vptr
// D_@A5@; words at +0xC94 / +0xC98 = 0; this->unk0 = g. Returns this. Interpretation TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" const u32 D_@A0@[];
extern "C" u8 D_@A2@[];
extern "C" u8 D_@A3@[];
extern "C" u8 D_@A5@[];
extern "C" void func_@A1@(u8* self, void* a, u32 g);
extern "C" void func_@A4@(u8* sub);
extern "C" u8* func_@SELF@(u8* self, void* a) {
    u32 g = D_@A0@[0];
    func_@A1@(self, a, g);
    *(void**)(self + 0x1C) = D_@A2@;
    *(void**)(self + 0x48) = D_@A3@;
    u8* sub = self + 0xC38;
    self[0xC30] = 0;
    func_@A4@(sub);
    *(void**)sub = D_@A5@;
    *(u32*)(self + 0xC94) = 0;
    *(u32*)(self + 0xC98) = 0;
    *(u32*)self = g;
    return self;
}
