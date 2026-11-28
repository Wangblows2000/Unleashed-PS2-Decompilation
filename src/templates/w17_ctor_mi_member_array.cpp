// Family template: constructor with two vtable pointers (+0x1C, +0x48), plain function (cf. w17_ctor_mi_member_gpword2):
// base constructor func_@A0@(this); vptrs D_@A1@ / D_@A2@; byte +@N0@ = 0; member at +@N1@ built by func_00161C20 and
// given vptr D_@A3@; func_@A5@(this+@N2@); array constructed by func_00539740(this+@N3@, ctor func_@A6@, dtor
// func_@A7@, element size @N4@, count @N5@); this->unk0 = D_@A4@[0]; func_0041BBA0(this+@N6@, @N7@, word +@N8@, 0).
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
extern "C" void func_00539740(void* p, void* ctor, void* dtor, s32 size, s32 n);
extern "C" void func_@A6@(void* p);
extern "C" void func_@A7@(void* p, s32 a);
extern "C" void func_0041BBA0(void* p, s32 a, s32 b, s32 c);
extern "C" u8* func_@SELF@(u8* self) {
    func_@A0@(self);
    *(void**)(self + 0x1C) = D_@A1@;
    *(void**)(self + 0x48) = D_@A2@;
    u8* m = self + @N1@;
    self[@N0@] = 0;
    func_00161C20(m);
    *(void**)m = D_@A3@;
    func_@A5@(self + @N2@);
    func_00539740(self + @N3@, (void*)func_@A6@, (void*)func_@A7@, @N4@, @N5@);
    *(u32*)self = D_@A4@[0];
    func_0041BBA0(self + @N6@, @N7@, *(s32*)(self + @N8@), 0);
    return self;
}
