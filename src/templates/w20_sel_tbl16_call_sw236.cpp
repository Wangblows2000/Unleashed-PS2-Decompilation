// Family template: selector returning entries of a 16-byte table D_A1 by D_A0[1] after a check call: switch 2,3,6 else base; check true -> +64
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" int func_@A2@(void*);
extern "C" u8* func_@SELF@() {
    int s = D_@A0@[1];
    if (func_@A2@(D_@A0@)) return D_@A1@ + 64; switch (s) { case 2: return D_@A1@ + 16; case 3: return D_@A1@ + 32; case 6: return D_@A1@ + 48; default: return D_@A1@; }
}
