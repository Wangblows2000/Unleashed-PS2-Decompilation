// Family template: `return func_@A0@(*(void**)(self+@N0@), b, 1)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, s32 b, s32 c);
extern "C" void* func_@SELF@(u8* self, s32 b) {
    return func_@A0@(*(void**)(self + @N0@), b, 1);
}
