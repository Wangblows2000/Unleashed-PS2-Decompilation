// Family template: r = func_@A0@(a, 0); if (r) func_@A1@(r);
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, int b);
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@(void* a) {
    void* r = func_@A0@(a, 0);
    if (r) func_@A1@(r);
}
