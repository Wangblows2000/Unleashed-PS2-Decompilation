// Family template: func_@A2@(d, D_@A0@, n + 1); if (n == @N0@) func_@A2@(d, D_@A1@, d). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[], D_@A1@[];
extern "C" void func_@A2@(void* d, void* s, int n);
extern "C" void func_@SELF@(void* unused, void* d, int n) {
    func_@A2@(d, D_@A0@, n + 1);
    if (n == @N0@) func_@A2@(d, D_@A1@, (int)(u32)d);
}
