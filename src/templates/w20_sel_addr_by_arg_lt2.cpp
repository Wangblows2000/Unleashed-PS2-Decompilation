// Family template: returns address of one of two data objects depending on (u32)b < 2.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" u8* func_@SELF@(int a, u32 b) {
    return b < 2 ? D_@A0@ : D_@A1@;
}
