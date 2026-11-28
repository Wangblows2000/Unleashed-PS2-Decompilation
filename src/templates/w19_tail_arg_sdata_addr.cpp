// Family template: `func_@A0@(a, &D_@A1@)` tail call, D_@A1@ small-data object. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 D_@A1@;
extern "C" void func_@A0@(void* a, void* b);
extern "C" void func_@SELF@(void* a) {
    func_@A0@(a, &D_@A1@);
}
