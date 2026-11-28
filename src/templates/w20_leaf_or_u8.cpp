// Family template: returns (a|b)&0xFF for u8 args.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 func_@SELF@(u8 a, u8 b) {
    return a | b;
}
