// Family template: tail-calls func_@A0@(1.0f / x). Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(f32 v);
extern "C" void func_@SELF@(f32 x) {
    func_@A0@(1.0f / x);
}
