// Family template: if (a && T[0]) return T[0](a); return -1; T = absolute (non-$gp) function pointer table symbol. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
typedef s32 (*W19Fn_@SELF@)(void*);
extern W19Fn_@SELF@ D_@A0@[];
extern "C" s32 func_@SELF@(void* a) {
    if (a) { if (D_@A0@[0]) return D_@A0@[0](a); }
    return -1;
}
