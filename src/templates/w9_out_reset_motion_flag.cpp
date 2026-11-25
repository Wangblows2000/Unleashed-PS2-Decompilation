// Family template (TENTATIVE): func_@A0@(o, @N0@, 0); func_@A1@(o, 0); out->unk8 = 0; o->unk@N1@ (u8) = 0;
// out->unkC = func_@A2@() ? 1 : 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* o, s32 id, s32 a);
extern "C" void func_@A1@(void* o, s32 a);
extern "C" s32 func_@A2@();
extern "C" void func_@SELF@(u8* out, u8* o) {
    func_@A0@(o, @N0@, 0);
    func_@A1@(o, 0);
    *(u32*)(out + 8) = 0;
    o[@N1@] = 0;
    if (func_@A2@()) {
        *(u32*)(out + 0xC) = 1;
    } else {
        *(u32*)(out + 0xC) = 0;
    }
}
