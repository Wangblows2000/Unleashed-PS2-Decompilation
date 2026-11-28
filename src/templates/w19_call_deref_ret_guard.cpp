// Family template: if (!*(s32*)self) return 0; return func_@A0@(*(s32*)self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32 a);
extern "C" s32 func_@SELF@(s32* self) {
    if (*self) return func_@A0@(*self);
    return 0;
}
