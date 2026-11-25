// Family template: forwards (a, s, b) to func_@A1@(a, s, b, func_@A0@(s)) where func_@A0@ is strlen-like
// (e.g. an MSL string member taking a C string and its length). Interpretation TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@A0@(const char* s);
extern "C" void func_@A1@(void* a, const char* s, void* b, u32 len);
extern "C" void func_@SELF@(void* a, const char* s, void* b) {
    func_@A1@(a, s, b, func_@A0@(s));
}
