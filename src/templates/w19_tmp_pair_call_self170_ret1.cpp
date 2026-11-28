// Family template: func_@A1@(t1, *(s32*)(self+0x170)); func_@A2@(t2, *(s32*)(b+0x10), t1); vptrs = D_@A3@; return 1. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A3@[];
extern "C" void func_@A1@(u8* t, s32 a);
extern "C" void func_@A2@(u8* t, s32 a, u8* c);
extern "C" s32 func_@SELF@(u8* self, u8* b) {
    u8 t1[16];
    u8 t2[16];
    func_@A1@(t1, *(s32*)(self + 0x170));
    func_@A2@(t2, *(s32*)(b + 0x10), t1);
    *(u32*)(t2 + 0xC) = (u32)D_@A3@;
    *(u32*)(t1 + 0xC) = (u32)D_@A3@;
    return 1;
}
