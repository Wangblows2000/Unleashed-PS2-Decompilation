// Family template: `s32 r; func_@A0@(a, b, &r); return r;` -- the first argument (this) is unused.
// Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b, s32* out);
extern "C" s32 func_@SELF@(void* self, void* a, void* b) {
    s32 r;
    func_@A0@(a, b, &r);
    return r;
}
