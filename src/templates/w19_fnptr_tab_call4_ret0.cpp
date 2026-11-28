// Family template: if (b && a && T[0]) return T[0](a, c, b, 0); return 0;  T = absolute function pointer table symbol. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
typedef s32 (*W19Fn_@SELF@)(void*, void*, s32, s32);
extern W19Fn_@SELF@ D_@A0@[];
extern "C" s32 func_@SELF@(void* a, s32 b, void* c) {
    if (b) { if (a) { if (D_@A0@[0]) return D_@A0@[0](a, c, b, 0); } }
    return 0;
}
