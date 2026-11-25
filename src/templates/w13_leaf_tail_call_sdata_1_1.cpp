// Family template: tail call func_@A0@(D_@A1@, 1, 1) with the small-data word D_@A1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A1@;
extern "C" void func_@A0@(void* o, s32 a, s32 b);
extern "C" void func_@SELF@() {
    func_@A0@(D_@A1@, 1, 1);
}
