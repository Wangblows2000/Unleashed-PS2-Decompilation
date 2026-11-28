// Family template: func_@A1@(func_@A0@(), x) with float arg preserved across the first call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void);
extern "C" void func_@A1@(void* p, f32 x);
extern "C" void func_@SELF@(f32 x) {
    func_@A1@(func_@A0@(), x);
}
