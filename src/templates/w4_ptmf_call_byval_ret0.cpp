// Family template: invoke a pointer-to-member function passed by value (12-byte MW PMF, copied to the
// stack) on obj with no arguments; return 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_PMF_VOID
#define DEF_W4_PMF_VOID
struct W4PmfObj { void Run(); };
typedef void (W4PmfObj::*W4PmfVoid)();
#endif
extern "C" s32 func_@SELF@(W4PmfObj* obj, W4PmfVoid pmf) {
    (obj->*pmf)();
    return 0;
}
