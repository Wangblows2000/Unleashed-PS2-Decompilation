// Family template: g = global object pointer (gp-relative); if (g == 0) return 0; return *(s32*)(g+0x30). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" s32 func_@SELF@(void) {
    u8* g = D_@A0@;
    if (g == 0) return 0;
    return *(s32*)(g + 0x30);
}
