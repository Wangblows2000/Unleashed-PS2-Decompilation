// Family template: std::min<unsigned>(const T& a, const T& b) out of line: returns b < a ? &b : &a. TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" const u32* func_@SELF@(const u32* a, const u32* b) {
    return (*b < *a) ? b : a;
}
