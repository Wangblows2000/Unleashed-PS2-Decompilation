// Family template: set-find helper (names UNKNOWN, TENTATIVE): func_@A0@(&out, o, &key) with key a copy of the argument; returns out != o + 4.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void** out, void* o, int* k);
extern "C" int func_@SELF@(u8* o, int a) {
    void* out;
    int t = a;
    func_@A0@(&out, o, &t);
    return out != o + 4;
}
