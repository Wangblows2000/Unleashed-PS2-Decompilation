// Family template: if (check(D_A0)) return D_A1 + 48; switch (D_A0[1]) { case 2: D_A1 + 16; case 6: D_A1 + 32; default: D_A1 }.
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" int func_@A2@(void*);
extern "C" u8* func_@SELF@() {
    int s = D_@A0@[1];
    if (func_@A2@(D_@A0@)) return D_@A1@ + 48;
    switch (s) { case 2: return D_@A1@ + 16; case 6: return D_@A1@ + 32; default: return D_@A1@; }
}
