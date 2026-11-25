// Family template: `func_@A2@(func_@A1@(D_@A0@), arg);` with D_@A0@ a small-data word. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* D_@A0@;
extern "C" void* func_@A1@(void* p);
extern "C" void func_@A2@(void* a, void* b);
extern "C" void func_@SELF@(void* arg) {
    func_@A2@(func_@A1@(D_@A0@), arg);
}
