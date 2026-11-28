// Family template: if (flag) func_@A0@(c); else func_@A1@(c). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* c);
extern "C" void func_@A1@(void* c);
extern "C" void func_@SELF@(void* a, s32 flag, void* c) {
    if (flag) func_@A0@(c);
    else func_@A1@(c);
}
