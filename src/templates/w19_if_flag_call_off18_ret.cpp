// Family template: if (!(*(u32*)b & 0x8000000)) return 1; return func_@A0@(*(s32*)(self+0x80) + 0x18). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u8* p);
extern "C" s32 func_@SELF@(u8* self, u32* b) {
    if (*b & 0x8000000) return func_@A0@(*(u8**)(self + 0x80) + 0x18);
    return 1;
}
