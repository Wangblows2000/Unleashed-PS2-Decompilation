// Family template: constructor with two vtable pointers (+0x1C, +0x48), plain function (cf. w17_ctor_mi_members_gpword):
// base constructor func_@A0@(this); vptrs D_@A1@ / D_@A2@; byte +@N0@ = 0; member at +@N1@ built by func_00161C20
// then given vptr D_@A3@; func_@A5@(this+@N2@); this->unk0 = D_@A4@[0]; func_@A6@(this+@N3@, @N4@, word +@N5@, 0).
// Returns this. TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A1@[];
extern "C" u8 D_@A2@[];
extern "C" u8 D_@A3@[];
extern "C" u32 D_@A4@[];
extern "C" void func_@A0@(u8* self);
extern "C" void func_00161C20(void* p);
extern "C" void func_@A5@(void* p);
extern "C" void func_@A6@(void* p, s32 a, s32 b, s32 c);
extern "C" u8* func_@SELF@(u8* self) {
    func_@A0@(self);
    *(void**)(self + 0x1C) = D_@A1@;
    *(void**)(self + 0x48) = D_@A2@;
    u8* m = self + @N1@;
    self[@N0@] = 0;
    func_00161C20(m);
    *(void**)m = D_@A3@;
    func_@A5@(self + @N2@);
    *(u32*)self = D_@A4@[0];
    func_@A6@(self + @N3@, @N4@, *(s32*)(self + @N5@), 0);
    return self;
}
