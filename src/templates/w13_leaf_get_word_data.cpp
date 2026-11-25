// Family template: returns the word D_@A0@ (not small data: lui + lw). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@[];
extern "C" u32 func_@SELF@() {
    return D_@A0@[0];
}
