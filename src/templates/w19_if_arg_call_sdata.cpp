// Family template: `if (a) func_@A0@(D_@A1@)`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A1@;
extern "C" void func_@A0@(void* d);
extern "C" void func_@SELF@(void* a) {
    if (a) func_@A0@(D_@A1@);
}
