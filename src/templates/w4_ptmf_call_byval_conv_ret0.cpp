// Family template: invoke a by-value pointer-to-member function (12-byte MW PMF, copied to the stack) on obj
// with one argument produced by func_@A0@(tag, a, b), where tag is an empty object passed by value (a
// sign-extended zero byte in $a0); return 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_PMF_ARG
#define DEF_W4_PMF_ARG
struct W4Tag {};
struct W4PmfObjA { void Run(void* v); };
typedef void (W4PmfObjA::*W4PmfArg)(void*);
#endif
extern "C" void* func_@A0@(W4Tag t, void* a, void* b);
extern "C" s32 func_@SELF@(W4PmfObjA* obj, W4PmfArg pmf, void* a, void* b) {
    (obj->*pmf)(func_@A0@(W4Tag(), a, b));
    return 0;
}
