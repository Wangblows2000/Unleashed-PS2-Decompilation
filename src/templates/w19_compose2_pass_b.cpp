// Family template: `return func_@A1@(func_@A0@(a), b)`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a);
extern "C" void* func_@A1@(void* r, void* b);
extern "C" void* func_@SELF@(void* a, void* b) {
    return func_@A1@(func_@A0@(a), b);
}
