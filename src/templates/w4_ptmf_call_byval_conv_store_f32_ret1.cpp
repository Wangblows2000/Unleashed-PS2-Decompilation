// Family template: invoke a by-value pointer-to-member function (12-byte MW PMF, copied to the stack) on obj
// with one argument produced by func_@A0@(tag, vm, b) (tag: empty object passed by value), hand its float
// result to func_@A1@(vm, value); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_PMF_ARG_F32
#define DEF_W4_PMF_ARG_F32
struct W4Tag {};
struct W4PmfObjAR { f32 Run(void* v); };
typedef f32 (W4PmfObjAR::*W4PmfArgRetF)(void*);
#endif
extern "C" void* func_@A0@(W4Tag t, void* a, void* b);
extern "C" void func_@A1@(void* a, f32 v);
extern "C" s32 func_@SELF@(W4PmfObjAR* obj, W4PmfArgRetF pmf, void* vm, void* b) {
    func_@A1@(vm, (obj->*pmf)(func_@A0@(W4Tag(), vm, b)));
    return 1;
}
