// Family template: selector over D_A0[1] cases 0,2,3,5 into 16-byte table D_A1 after a check call (+64 when true)
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" int func_@A2@(void*);
extern "C" u8* func_@SELF@() {
    int s = D_@A0@[1];
    if (func_@A2@(D_@A0@)) return D_@A1@ + 64; switch (s) { case 0: return D_@A1@; case 2: return D_@A1@ + 16; case 3: return D_@A1@ + 32; case 5: return D_@A1@ + 48; default: return 0; }
}
