// Family template: `if (func_@A0@(self, @N0@)) return *(s32*)(self+@N1@); return 0;`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self, s32 v);
extern "C" s32 func_@SELF@(u8* self) {
    if (func_@A0@(self, @N0@)) return *(s32*)(self + @N1@);
    return 0;
}
