// Family template: if-chain on D_A0[0] == 3/4/6 returning D_A1 + 0/16/32, else 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" u8* func_@SELF@() {
    int v = D_@A0@[0];
    if (v == 3) return D_@A1@;
    if (v == 4) return D_@A1@ + 16;
    if (v == 6) return D_@A1@ + 32;
    return 0;
}
