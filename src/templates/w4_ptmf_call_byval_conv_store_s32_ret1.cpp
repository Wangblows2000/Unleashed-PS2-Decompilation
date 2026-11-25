// Family template: invoke a by-value pointer-to-member function (12-byte MW PMF, copied to the stack) on obj
// with one argument produced by func_@A0@(tag, vm, b) (tag: empty object passed by value), hand its s32
// result to func_@A1@(vm, (s32) value); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_PMF_ARG_S32
#define DEF_W4_PMF_ARG_S32
struct W4Tag {};
struct W4PmfObjARi { s32 Run(void* v); };
typedef s32 (W4PmfObjARi::*W4PmfArgRetI)(void*);
#endif
extern "C" void* func_@A0@(W4Tag t, void* a, void* b);
extern "C" void func_@A1@(void* a, s32 v);
extern "C" s32 func_@SELF@(W4PmfObjARi* obj, W4PmfArgRetI pmf, void* vm, void* b) {
    func_@A1@(vm, (obj->*pmf)(func_@A0@(W4Tag(), vm, b)));
    return 1;
}
