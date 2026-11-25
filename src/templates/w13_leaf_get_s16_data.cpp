// Family template: returns the s16 D_@A0@ (not small data: lui + lh). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s16 D_@A0@[];
extern "C" s16 func_@SELF@() {
    return D_@A0@[0];
}
