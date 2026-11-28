// Family template: return D_A0[0] == 0 ? D_A1 : D_A1 + 16 (two entries of a 16-byte table chosen by an extern word).
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" u8* func_@SELF@() {
    return D_@A0@[0] == 0 ? D_@A1@ : D_@A1@ + 16;
}
