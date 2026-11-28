// Family template: V2 f(const Arr* a, s32 i): local r (uninitialised); when 0 < i <= a->count, func_@A0@(&r)
// (init) then func_@A1@(a->unk4, i, &r) (fetch); r returned through the hidden pointer (FPU word copy).
// Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16AgV2 {
    float x;
    float y;
};
struct W16AgArr {
    s32 count;
    void* unk4;
};
extern "C" void func_@A0@(W16AgV2* r);
extern "C" void func_@A1@(void* h, s32 i, W16AgV2* r);
extern "C" W16AgV2 func_@SELF@(const W16AgArr* a, s32 i) {
    W16AgV2 r;
    if (i > 0 && i <= a->count) {
        func_@A0@(&r);
        func_@A1@(a->unk4, i, &r);
    }
    return r;
}
