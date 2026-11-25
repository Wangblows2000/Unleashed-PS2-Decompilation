// Family template: `return &self->data[i];` for an array of 8-byte elements whose pointer is the first word of
// the object. No relocations; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_ARR8
#define DEF_W12_ARR8
struct W12Elem8 { u32 a; u32 b; };
struct W12Arr8 { W12Elem8* data; };
#endif
extern "C" W12Elem8* func_@SELF@(W12Arr8* self, s32 i) {
    return &self->data[i];
}
