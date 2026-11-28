// Family template: forwarder `func_@A0@(a, 0, b, c)` as a tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, s32 z, void* b, void* c);
extern "C" void* func_@SELF@(void* a, void* b, void* c) {
    return func_@A0@(a, 0, b, c);
}
