// Family template: `return &base[i];` for 16-byte elements. No relocations; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_E16
#define DEF_W12_E16
struct W12Elem16 { u32 w[4]; };
#endif
extern "C" W12Elem16* func_@SELF@(W12Elem16* base, s32 i) {
    return &base[i];
}
