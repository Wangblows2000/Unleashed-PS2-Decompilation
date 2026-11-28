// Family template: builds a 0x40-byte stack temp with func_@A0@(tmp, *a, *b), allocates @N0@ bytes, constructs with func_@A1@(p, tmp) when non-null, stores p to *out.
// Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
extern "C" void func_@A0@(void* t, int a, int b);
extern "C" void func_@A1@(void* p, void* t);
extern "C" void func_@SELF@(void** out, int* a, int* b) {
    u8 t[0x40];
    func_@A0@(t, *a, *b);
    void* p = func_000D6BD0(@N0@);
    if (p) func_@A1@(p, t);
    *out = p;
}
