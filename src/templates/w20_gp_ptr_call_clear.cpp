// Family template: if (D_@A0@) { func_@A1@(D_@A0@); D_@A0@ = 0; }
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@() {
    if (D_@A0@) {
        func_@A1@(D_@A0@);
        D_@A0@ = 0;
    }
}
