// Family template: p = func_@A0@(this, b...); if p is set, calls func_@A1@(p, 0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a);
extern "C" void func_@A1@(void* p, s32 k);
extern "C" void func_@SELF@(void* a) {
    void* p = func_@A0@(a);
    if (p) func_@A1@(p, 0);
}
