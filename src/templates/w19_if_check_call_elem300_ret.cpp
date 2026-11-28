// Family template: if (func_@A0@(self, i)) return func_@A1@(&elems[i]) with 0x300-byte elements at offset 0; else return 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19El_@SELF@ { u8 pad[0x300]; };
extern "C" s32 func_@A0@(void* self, s32 i);
extern "C" s32 func_@A1@(void* e);
extern "C" s32 func_@SELF@(void* self, s32 i) {
    if (func_@A0@(self, i)) return func_@A1@(&((W19El_@SELF@*)self)[i]);
    return 0;
}
