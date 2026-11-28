// Family template: if (D_@A0@ (gp function pointer)) D_@A0@(); else func_@A1@();
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void (*D_@A0@)();
extern "C" void func_@A1@();
extern "C" void func_@SELF@() {
    if (D_@A0@) D_@A0@();
    else func_@A1@();
}
