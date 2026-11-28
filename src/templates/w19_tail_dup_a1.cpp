// Family template: forwarder `func_@A0@(a, b, b, c, d, e)` (second argument duplicated), tail call.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b, void* b2, void* c, void* d, void* e);
extern "C" void func_@SELF@(void* a, void* b, void* c, void* d, void* e) {
    func_@A0@(a, b, b, c, d, e);
}
