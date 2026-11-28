// Family template: u32 f(const Arr* a, s32 i, u32 type): when 0 < i <= a->count and
// func_@A0@(a->unk4, i, &value, &t) >= 0 and t == type, returns value; otherwise 0. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16AtArr {
    s32 count;
    void* unk4;
};
extern "C" s32 func_@A0@(void* h, s32 i, u32* value, u32* type);
extern "C" u32 func_@SELF@(const W16AtArr* a, s32 i, u32 type) {
    u32 t;
    u32 value;
    if (i > 0 && i <= a->count) {
        if (func_@A0@(a->unk4, i, &value, &t) >= 0 && type == t) return value;
    }
    return 0;
}
