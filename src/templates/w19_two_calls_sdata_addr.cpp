// Family template: func_@A1@(&D_@A0@); func_@A2@(&D_@A0@) with D_@A0@ a small-data object. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s32 D_@A0@;
extern "C" void func_@A1@(void* p);
extern "C" void func_@A2@(void* p);
extern "C" void func_@SELF@(void) {
    func_@A1@(&D_@A0@);
    func_@A2@(&D_@A0@);
}
