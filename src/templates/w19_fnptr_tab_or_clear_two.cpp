// Family template: if (T[0]) T[0](); else { if (a) *a = 0; if (b) *b = 0; }  T = absolute function pointer table symbol. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
typedef void (*W19Fn_@SELF@)();
extern W19Fn_@SELF@ D_@A0@[];
extern "C" void func_@SELF@(s32* a, s32* b) {
    if (D_@A0@[0]) { D_@A0@[0](); }
    else { if (a) *a = 0; if (b) *b = 0; }
}
