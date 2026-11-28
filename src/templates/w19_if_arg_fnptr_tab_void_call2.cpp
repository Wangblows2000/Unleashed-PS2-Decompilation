// Family template: if (a) { if (T1[0]) T2[0](a); }  T1/T2 absolute function pointer table symbols. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
typedef void (*W19Fn_@SELF@)(void*);
extern W19Fn_@SELF@ D_@A0@[];
extern W19Fn_@SELF@ D_@A1@[];
extern "C" void func_@SELF@(void* a) {
    if (a) { if (D_@A0@[0]) D_@A1@[0](a); }
}
