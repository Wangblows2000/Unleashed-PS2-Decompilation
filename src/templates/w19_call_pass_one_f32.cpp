// Family template: call func_@A0@(); then func_@A1@(result, 1.0f). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void);
extern "C" void func_@A1@(void* p, f32 f);
extern "C" void func_@SELF@(void) {
    func_@A1@(func_@A0@(), 1.0f);
}
