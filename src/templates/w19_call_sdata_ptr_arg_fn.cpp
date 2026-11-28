// Family template: `return func_@A1@(self, func_@A0@(D_@A2@), b)`... see body. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A2@;
extern "C" void* func_@A0@(void* d);
extern "C" void func_@A1@(void* self, void* r, void* b);
extern "C" void func_@SELF@(void* self, void* b) {
    func_@A1@(self, func_@A0@(D_@A2@), b);
}
