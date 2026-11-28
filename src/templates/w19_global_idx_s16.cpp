// Family template: returns s16 element i of the global array D_@A0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s16 D_@A0@[];
extern "C" s32 func_@SELF@(s32 i) {
    return D_@A0@[i];
}
