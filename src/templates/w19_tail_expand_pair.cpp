// Family template: forwarder `func_@A0@(self, self[0], self[1])` (first two words passed on), tail call.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b, void* c);
extern "C" void func_@SELF@(void** self) {
    func_@A0@(self, self[0], self[1]);
}
