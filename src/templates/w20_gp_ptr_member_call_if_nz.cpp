// Family template: if (D_@A0@->w@N0@ != 0) func_@A1@(D_@A0@->w@N0@)
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@() {
    void* p = *(void**)(D_@A0@ + @N0@);
    if (p) func_@A1@(p);
}
