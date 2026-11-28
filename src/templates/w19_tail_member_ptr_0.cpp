// Family template: `return func_@A0@(*(void**)(self + @N0@), 0)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, s32 b);
extern "C" void* func_@SELF@(u8* self) {
    return func_@A0@(*(void**)(self + @N0@), 0);
}
