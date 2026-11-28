// Family template: --D_@A1@; if (D_@A0@ && D_@A1@ == 0) { D_@A0@->h4 |= 1; D_@A0@ = 0; }
// SYMBOL: func_@SELF@
#include "common.h"
struct S_@A0@ { u32 w0; u16 h4; };
extern S_@A0@* D_@A0@;
extern s32 D_@A1@;
extern "C" void func_@SELF@() {
    --D_@A1@;
    if (D_@A0@ && D_@A1@ == 0) {
        D_@A0@->h4 |= 1;
        D_@A0@ = 0;
    }
}
