// Family template: if (check(D_A0)) return D_A1 + 32; return D_A3[0] == 0 ? D_A1 : D_A1 + 16;
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern int D_@A3@[];
extern u8 D_@A1@[];
extern "C" int func_@A2@(void*);
extern "C" u8* func_@SELF@() {
    if (func_@A2@(D_@A0@)) return D_@A1@ + 32;
    return D_@A3@[0] == 0 ? D_@A1@ : D_@A1@ + 16;
}
