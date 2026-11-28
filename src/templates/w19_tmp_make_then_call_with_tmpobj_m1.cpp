// Family template: t1 = f(b->N0); tmp t2 = {-1.0f,0,0,vptr}; g(self, t1, t2); return 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A2@[];
extern "C" void func_@A0@(u8* t, s32 a);
extern "C" void func_@A1@(u8* self, u8* a, u8* b);
extern "C" s32 func_@SELF@(u8* self, u8* b) {
    u8 t1[0x40];
    u8 t2[16];
    func_@A0@(t1, *(s32*)(b + @N0@));
    *(volatile u32*)(t2 + 0xC) = (u32)D_@A2@;
    *(volatile f32*)(t2 + 0) = -1.0f;
    *(volatile s32*)(t2 + 4) = 0;
    *(volatile s32*)(t2 + 8) = 0;
    func_@A1@(self, t1, t2);
    *(volatile u32*)(t2 + 0xC) = (u32)D_@A2@;
    return 0;
}
