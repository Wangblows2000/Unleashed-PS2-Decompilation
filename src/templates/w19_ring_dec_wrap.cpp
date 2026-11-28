// Family template: ring index: if (--*(s32*)(self+4) < 0) *(s32*)(self+4) = D_@A0@ - 1 (small-data limit). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s32 D_@A0@;
extern "C" void func_@SELF@(s32* self) {
    s32 i = self[1] - 1;
    self[1] = i;
    if (i < 0) self[1] = D_@A0@ - 1;
}
