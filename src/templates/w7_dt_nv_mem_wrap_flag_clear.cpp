// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +@N0@ (inline destructor) wraps a
// u8 flag holder whose inline destructor clears the flag when set.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct W7Flag {
    u8 f;
    ~W7Flag() {
        if (f) f = 0;
    }
};
struct W7FlagWrap {
    W7Flag f;
    ~W7FlagWrap() {}
};
struct CD_@SELF@ {
    ~CD_@SELF@();
    u8 pad0[@N0@];
    W7FlagWrap m;
};
CD_@SELF@::~CD_@SELF@() {}
