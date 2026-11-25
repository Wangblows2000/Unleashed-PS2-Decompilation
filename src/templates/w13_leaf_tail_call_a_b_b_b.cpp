// Family template: tail call func_@A0@(a, b, b, b). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b, void* c, void* d);
extern "C" void func_@SELF@(void* a, void* b) {
    func_@A0@(a, b, b, b);
}
