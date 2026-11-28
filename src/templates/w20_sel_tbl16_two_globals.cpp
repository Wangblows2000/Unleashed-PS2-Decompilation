// Family template: nested selector over D_A0[1] (3,4,6) and D_A0[0] == N0 returning entries of a 16-byte table D_A1.
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" u8* func_@SELF@() {
    int a = D_@A0@[1];
    int b = D_@A0@[0];
    if (a == 3) return b == @N0@ ? D_@A1@ + 48 : D_@A1@;
    if (a == 4) return D_@A1@ + 16;
    if (a == 6) return D_@A1@ + 32;
    return 0;
}
