// Family template: lazily created global: `if (!g) g = create(); return g;` with g a 32-bit small-data
// global D_@A0@ and create func_@A1@ (no arguments). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* D_@A0@;
extern "C" void* func_@A1@(void);
extern "C" void* func_@SELF@(void) {
    if (!D_@A0@) D_@A0@ = func_@A1@();
    return D_@A0@;
}
