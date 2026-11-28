// Family template: `return func_@A0@(a, (u16)b)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, u32 b);
extern "C" void* func_@SELF@(void* a, u16 b) {
    return func_@A0@(a, b);
}
