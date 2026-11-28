// Family template: *a = *b (byte); returns a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* a, u8* b) {
    *a = *b;
    return a;
}
