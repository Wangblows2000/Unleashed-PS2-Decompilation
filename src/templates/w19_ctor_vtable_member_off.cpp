// Family template: vptr store of address D_@A0@ at +@N0@, three more zero stores, byte flags. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" u8* func_@SELF@(u8* self) {
    *(u32*)(self + @N0@) = (u32)D_@A0@;
    *(u8*)(self + 8) = 0;
    *(s32*)(self + 4) = 0;
    *(u8*)self = 0;
    return self;
}
