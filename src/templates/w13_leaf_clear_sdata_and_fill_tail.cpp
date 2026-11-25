// Family template: clears the small-data word D_@A2@, then tail call func_@A0@(D_@A1@, 0, @N0@) (memset-like). Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A2@;
extern "C" u8 D_@A1@[];
extern "C" void func_@A0@(void* p, s32 v, u32 n);
extern "C" void func_@SELF@() {
    D_@A2@ = 0;
    func_@A0@(D_@A1@, 0, @N0@);
}
