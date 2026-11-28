// Family template: `return func_@A0@(self + @N0@, 0.0f)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* p, f32 x);
extern "C" void* func_@SELF@(u8* self) {
    return func_@A0@(self + @N0@, 0.0f);
}
