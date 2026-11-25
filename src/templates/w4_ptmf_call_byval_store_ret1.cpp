// Family template: invoke a pointer-to-member function passed by value (12-byte MW PMF, copied to the
// stack) on obj, hand its 32-bit result to func_@A0@(out, result); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_PMF_RET
#define DEF_W4_PMF_RET
struct W4PmfObjR { s32 Run(); };
typedef s32 (W4PmfObjR::*W4PmfRet)();
#endif
extern "C" void func_@A0@(void* out, s32 v);
extern "C" s32 func_@SELF@(W4PmfObjR* obj, W4PmfRet pmf, void* out) {
    func_@A0@(out, (obj->*pmf)());
    return 1;
}
