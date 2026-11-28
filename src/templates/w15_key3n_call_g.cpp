// Family template: func_@A3@(this, func_@A2@(func_@A0@(&a, @N1@), func_@A1@(&b, @N0@)), D_@A4@[0]) where a and b are
// 16-byte locals filled by the callees, which return pointers. Seed ENM_DAY 0x008FB790. Types and names UNKNOWN
// (TENTATIVE: key/handle construction).
// SYMBOL: func_@SELF@
#include "common.h"
struct W15T16 { u32 w[4]; };
extern "C" W15T16* func_@A0@(W15T16* out, s32 n);
extern "C" W15T16* func_@A1@(W15T16* out, s32 n);
extern "C" void* func_@A2@(W15T16* a, W15T16* b);
extern "C" void func_@A3@(void* s, void* k, u32 v);
extern "C" u32 D_@A4@[];
extern "C" void func_@SELF@(void* s) {
    W15T16 a;
    W15T16 b;
    func_@A3@(s, func_@A2@(func_@A0@(&a, @N1@), func_@A1@(&b, @N0@)), D_@A4@[0]);
}
