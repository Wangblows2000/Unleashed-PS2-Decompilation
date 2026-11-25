// Family template: invoke a by-value pointer-to-member function (12-byte MW PMF, copied to the stack) on obj
// with one float argument produced by func_@A0@(tag, a, b), where tag is an empty object passed by value
// (a sign-extended zero byte in $a0); return 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_PMF_ARGF
#define DEF_W4_PMF_ARGF
struct W4Tag {};
struct W4PmfObjAF { void Run(f32 v); };
typedef void (W4PmfObjAF::*W4PmfArgF)(f32);
#endif
extern "C" f32 func_@A0@(W4Tag t, void* a, void* b);
extern "C" s32 func_@SELF@(W4PmfObjAF* obj, W4PmfArgF pmf, void* a, void* b) {
    (obj->*pmf)(func_@A0@(W4Tag(), a, b));
    return 0;
}
