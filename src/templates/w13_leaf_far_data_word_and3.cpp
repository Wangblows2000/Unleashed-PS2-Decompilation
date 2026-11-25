// Family template: returns the word D_@A0@ & 3 (not small data). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@[];
extern "C" u32 func_@SELF@() {
    return D_@A0@[0] & 3;
}
