// Family template: func_@A0@(a, b); func_@A1@(a + 4, b + 4). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b);
extern "C" void func_@A1@(void* a, void* b);
extern "C" void func_@SELF@(u8* a, u8* b) {
    func_@A0@(a, b);
    func_@A1@(a + 4, b + 4);
}
