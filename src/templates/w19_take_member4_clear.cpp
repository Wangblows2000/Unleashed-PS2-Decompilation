// Family template: v = *(s32*)(self+4); *(s32*)(self+4) = 0; return v. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(s32* self) {
    s32 v = self[1];
    self[1] = 0;
    return v;
}
