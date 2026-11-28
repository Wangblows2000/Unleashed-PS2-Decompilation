// Family template: `p = func_@A0@(D_@A1@); return func_@A2@(p, p)` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A1@;
extern "C" void* func_@A0@(void* d);
extern "C" void func_@A2@(void* a, void* b);
extern "C" void func_@SELF@(void) {
    void* p = func_@A0@(D_@A1@);
    func_@A2@(p, p);
}
