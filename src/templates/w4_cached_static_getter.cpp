// Family template: accessor returning a cached pointer (small data D_@A2@)
// to a function-local static object D_@A3@ that is constructed by func_@A4@ on first use (guard byte D_@A5@)
// and registered with __register_global_object(obj, dtor func_@A7@, node D_@A8@). The original is a C++
// function-local static behind an inlined accessor; guard, object, node and pointer cache are written out
// with address-based names because the class is unknown. Same code; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_@A4@(void* obj);
extern "C" void func_@A7@(void* obj, s32 flags);
extern void* D_@A2@;
extern u8 D_@A3@[];
extern s8 D_@A5@;
extern u8 D_@A8@[];
extern "C" void* func_@SELF@(void) {
    if (!D_@A2@) {
        if (!D_@A5@) {
            func_@A4@(D_@A3@);
            __register_global_object(D_@A3@, (void*)func_@A7@, D_@A8@);
            D_@A5@ = 1;
        }
        D_@A2@ = D_@A3@;
    }
    return D_@A2@;
}
