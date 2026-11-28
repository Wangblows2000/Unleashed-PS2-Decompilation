// Family template: selector returning entries of a 16-byte table D_A1 by D_A0[1] after a check call: switch 0,2,3,5 else 0; check true -> +112
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" int func_@A2@(void*);
extern "C" u8* func_@SELF@() {
    int s = D_@A0@[1];
    if (func_@A2@(D_@A0@)) return D_@A1@ + 112; switch (s) { case 0: return D_@A1@; case 2: return D_@A1@ + 32; case 3: return D_@A1@ + 48; case 5: return D_@A1@ + 80; default: return 0; }
}
