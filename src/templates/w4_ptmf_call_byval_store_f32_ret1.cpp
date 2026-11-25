// Family template: invoke a pointer-to-member function passed by value (12-byte MW PMF, copied to the
// stack) on obj, hand its float result to func_@A0@(out, value); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_PMF_F32
#define DEF_W4_PMF_F32
struct W4PmfObjF { f32 Run(); };
typedef f32 (W4PmfObjF::*W4PmfF32)();
#endif
extern "C" void func_@A0@(void* out, f32 v);
extern "C" s32 func_@SELF@(W4PmfObjF* obj, W4PmfF32 pmf, void* out) {
    func_@A0@(out, (obj->*pmf)());
    return 1;
}
