// Family template: tail call func_@A0@(D_@A1@, a, b) where D_@A1@ is a small-data word (gp-relative).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A1@;
extern "C" void func_@A0@(void* obj, void* a, void* b);
extern "C" void func_@SELF@(void* a, void* b) {
    func_@A0@(D_@A1@, a, b);
}
