// Family template: return func_@A0@(self, *(s32*)self, b). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32* self, s32 v, s32 b);
extern "C" s32 func_@SELF@(s32* self, s32 b) {
    return func_@A0@(self, *self, b);
}
