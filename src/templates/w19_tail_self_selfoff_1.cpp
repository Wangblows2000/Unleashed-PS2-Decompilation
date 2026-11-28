// Family template: `return func_@A0@(self, self + @N0@, 1)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, void* b, s32 c);
extern "C" void* func_@SELF@(u8* self) {
    return func_@A0@(self, self + @N0@, 1);
}
