// Family template: return func_@A0@(b, c) (drops first argument). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* b, void* c);
extern "C" void* func_@SELF@(void* a, void* b, void* c) {
    return func_@A0@(b, c);
}
