// Family template: calls func_@A0@(&D_@A2@, 0) and func_@A1@(&D_@A3@, 0) on two small-data objects. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A2@;
extern u32 D_@A3@;
extern "C" void func_@A0@(void* p, s32 k);
extern "C" void func_@A1@(void* p, s32 k);
extern "C" void func_@SELF@() {
    func_@A0@(&D_@A2@, 0);
    func_@A1@(&D_@A3@, 0);
}
