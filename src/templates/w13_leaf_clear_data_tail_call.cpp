// Family template: tail call func_@A0@(D_@A1@, 0, @N0@) (memset-like clear of a global, TENTATIVE). Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 v, u32 n);
extern "C" u8 D_@A1@[];
extern "C" void func_@SELF@() {
    func_@A0@(D_@A1@, 0, @N0@);
}
