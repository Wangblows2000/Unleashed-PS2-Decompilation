// Family template: `x = func_@A1@(D_@A0@); func_@A2@(x, x, arg);` with D_@A0@ a small-data word. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* D_@A0@;
extern "C" void* func_@A1@(void* p);
extern "C" void func_@A2@(void* a, void* b, void* c);
extern "C" void func_@SELF@(void* arg) {
    void* x = func_@A1@(D_@A0@);
    func_@A2@(x, x, arg);
}
