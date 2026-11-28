// Family template: if (D_@A0@) D_@A0@->u16@4 |= 1.
// SYMBOL: func_@SELF@
#include "common.h"
struct S_@A0@ { u32 w0; u16 h4; };
extern S_@A0@* D_@A0@;
extern "C" void func_@SELF@() {
    if (D_@A0@) D_@A0@->h4 |= 1;
}
