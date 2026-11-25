// Family template: function whose first argument is an empty object passed by value (frame 0x20 evidence)
// and that returns `func_@A0@(a, b) == (N0 << 16 | N1)` (type-tag compare).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@A0@(void* a, void* b);
struct W12Empty {};
extern "C" bool func_@SELF@(W12Empty self, void* a, void* b) {
    return func_@A0@(a, b) == (((u32)@N0@ << 16) | @N1@);
}
