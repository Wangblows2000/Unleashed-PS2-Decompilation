// Family template: search entries of 4 bytes at self+0x1F4 (count u16 at self+0x274) for a pair of u16 equal to (a, b); return 1 if found else 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, s32 a, s32 b) {
    s32 n = *(u16*)(self + 0x274);
    s32 i;
    for (i = 0; i < n; i++) {
        u8* e = self + i * 4;
        if (*(u16*)(e + 0x1F4) == a && *(u16*)(e + 0x1F6) == b) return 1;
    }
    return 0;
}
