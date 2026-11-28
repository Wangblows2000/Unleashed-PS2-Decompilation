// Family template: forwarder `func_@A0@(a, b->w1, b->w2, c)` (two words of the second argument), tail call.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b, void* c, void* d);
extern "C" void func_@SELF@(void* a, void** b, void* c) {
    func_@A0@(a, b[1], b[2], c);
}
