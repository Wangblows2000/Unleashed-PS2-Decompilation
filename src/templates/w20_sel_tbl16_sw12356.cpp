// Family template: switch D_A0[1] cases 1,2,3,5,6 into 16-byte table D_A1 else 0
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" u8* func_@SELF@() {
    switch (D_@A0@[1]) { case 1: return D_@A1@; case 2: return D_@A1@ + 16; case 3: return D_@A1@ + 32; case 5: return D_@A1@ + 48; case 6: return D_@A1@ + 64; default: return 0; }
}
