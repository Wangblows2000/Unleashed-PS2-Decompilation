// Family template: m = *(s32*)(self+@N0@); if (m) return func_@A0@(m); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32 m);
extern "C" s32 func_@SELF@(u8* self) {
    s32 m = *(s32*)(self + @N0@);
    if (m) return func_@A0@(m);
    return 1;
}
