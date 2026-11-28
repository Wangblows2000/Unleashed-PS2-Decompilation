// Family template: if (check(D_A0)) return D_A1 + 16; if (D_A0[1] == 3) return D_A1; return 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" int func_@A2@(void*);
extern "C" u8* func_@SELF@() {
    int s = D_@A0@[1];
    if (func_@A2@(D_@A0@)) return D_@A1@ + 16;
    if (s == 3) return D_@A1@;
    return 0;
}
