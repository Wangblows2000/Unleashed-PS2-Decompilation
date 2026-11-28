// Family template (-O0): func_@A1@(func_@A0@()); return 0;
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void func_@A1@(void* p);
extern "C" int func_@SELF@(int a, int b) {
    func_@A1@(func_@A0@());
    return 0;
}
