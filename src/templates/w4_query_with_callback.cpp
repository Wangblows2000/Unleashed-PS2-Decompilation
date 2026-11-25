// Family template: `s32 r = 0; func_@A0@(a, b, &r, func_@A1@); return r;` -- runs a query/visitor with a
// callback function and returns the 32-bit result the callback wrote. Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A1@(void);
extern "C" void func_@A0@(void* a, void* b, s32* out, void (*cb)(void));
extern "C" s32 func_@SELF@(void* a, void* b) {
    s32 r = 0;
    func_@A0@(a, b, &r, func_@A1@);
    return r;
}
