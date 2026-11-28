// Family template: selector returning entries of a 16-byte table D_A1 by D_A0[1] after a check call: if-chain 1,4,6 else 0; check true -> +48
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" int func_@A2@(void*);
extern "C" u8* func_@SELF@() {
    int s = D_@A0@[1];
    if (func_@A2@(D_@A0@)) return D_@A1@ + 48; if (s == 1) return D_@A1@; if (s == 4) return D_@A1@ + 16; if (s == 6) return D_@A1@ + 32; return 0;
}
