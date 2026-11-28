// Family template: return func_@A0@(b, self + @N0@, 12) tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, void* b, s32 n);
extern "C" void* func_@SELF@(u8* self, void* b) {
    return func_@A0@(b, self + @N0@, 12);
}
