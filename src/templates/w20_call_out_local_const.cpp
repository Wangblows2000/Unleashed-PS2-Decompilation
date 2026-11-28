// Family template: int r = 0; func_@A0@(b, c, &r, func_@A1@); return r;  (A1 = callback address)
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A1@();
extern "C" void func_@A0@(int a, int b, int* r, void (*k)());
extern "C" int func_@SELF@(int a, int b, int c) {
    int r = 0;
    func_@A0@(b, c, &r, func_@A1@);
    return r;
}
