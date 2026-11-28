// Family template: r = func_@A0@(); if (r) func_@A1@(r);
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@() {
    void* r = func_@A0@();
    if (r) func_@A1@(r);
}
