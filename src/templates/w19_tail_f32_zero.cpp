// Family template: `return func_@A0@(0.0f)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(f32 x);
extern "C" void* func_@SELF@(void) {
    return func_@A0@(0.0f);
}
