// Family template: `func_@A1@(func_@A0@(a), 0);` -- call a getter, pass its result and zero on.
// Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a);
extern "C" void func_@A1@(void* obj, s32 v);
extern "C" void func_@SELF@(void* a) {
    func_@A1@(func_@A0@(a), 0);
}
