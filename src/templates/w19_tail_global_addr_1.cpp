// Family template: `func_@A1@(D_@A0@, 1)` as a tail call (global outside small data). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" void func_@A1@(void* g, s32 v);
extern "C" void func_@SELF@(void) {
    func_@A1@(D_@A0@, 1);
}
