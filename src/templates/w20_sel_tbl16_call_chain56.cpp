// Family template: if (check(D_A0)) return D_A1 + 32; D_A0[1] == 5 -> D_A1, == 6 -> D_A1 + 16, else 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" int func_@A2@(void*);
extern "C" u8* func_@SELF@() {
    int s = D_@A0@[1];
    if (func_@A2@(D_@A0@)) return D_@A1@ + 32;
    if (s == 5) return D_@A1@; if (s == 6) return D_@A1@ + 16; return 0;
}
