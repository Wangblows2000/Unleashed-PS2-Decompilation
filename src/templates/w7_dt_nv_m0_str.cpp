// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 is an MSL string (inline
// destructor: long form when bit 0 of the first word is set, operator delete on the data pointer at +8).
// Interpretation TENTATIVE. Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void __dl__FPv(void* p);
struct W7Str {
    u32 w0;
    u32 w4;
    char* data;
    ~W7Str() {
        if (w0 & 1) __dl__FPv(data);
    }
};
struct CD_@SELF@ {
    W7Str m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
