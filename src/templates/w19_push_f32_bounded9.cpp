// Family template: if (count < 9) { arr[count] = x; count++; func_@A0@(self, 1); } with count at 0x27C and arr at 0x280. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* self, s32 k);
extern "C" void func_@SELF@(u8* self, f32 x) {
    u32 n = *(u32*)(self + 0x27C);
    if (n < 9) {
        *(f32*)((u8*)(n * 4) + (s32)self + 0x280) = x;
        *(s32*)(self + 0x27C) = *(s32*)(self + 0x27C) + 1;
        func_@A0@(self, 1);
    }
}
