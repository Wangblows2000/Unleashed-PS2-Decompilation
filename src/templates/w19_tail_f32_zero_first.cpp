// Family template: `return func_@A0@(0.0f, x)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(f32 a, f32 b);
extern "C" void* func_@SELF@(f32 x) {
    return func_@A0@(0.0f, x);
}
