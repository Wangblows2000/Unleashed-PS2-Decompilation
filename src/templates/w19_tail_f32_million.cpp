// Family template: tail call func_@A0@((f32)1000000, x). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(f32 a, f32 b);
extern "C" void func_@SELF@(f32 x) {
    func_@A0@((f32)1000000, x);
}
