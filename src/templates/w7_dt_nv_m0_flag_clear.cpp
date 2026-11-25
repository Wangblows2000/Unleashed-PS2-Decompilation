// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 has an inline destructor that
// clears its u8 flag when set. Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct W7Flag {
    u8 f;
    ~W7Flag() {
        if (f) f = 0;
    }
};
struct CD_@SELF@ {
    W7Flag m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
