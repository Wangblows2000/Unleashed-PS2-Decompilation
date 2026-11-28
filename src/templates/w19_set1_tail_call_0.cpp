// Family template: *(s32*)(self+@N0@) = 1; return func_@A0@(self, 0) as a tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, s32 b);
extern "C" void* func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 1;
    return func_@A0@(self, 0);
}
