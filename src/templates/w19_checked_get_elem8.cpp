// Family template: bounds-checked fetch of an 8-byte element: if (i < 0 || i >= self->n) return 0; *out = arr[i]; return 1. n at +0x20, arr pointer at +0x24. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19E_@SELF@ { s32 a; s32 b; };
struct W19S_@SELF@ { u8 pad[0x20]; s32 n; W19E_@SELF@* arr; };
extern "C" s32 func_@SELF@(W19S_@SELF@* s, s32 i, W19E_@SELF@* out) {
    if (i < 0 || i >= s->n) return 0;
    *out = s->arr[i];
    return 1;
}
