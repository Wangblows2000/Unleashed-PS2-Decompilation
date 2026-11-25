// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 has an inline destructor that
// clears ten words (+0, +4, +8, +0xC, +0x18, +0x1C, +0x10, +0x14, +0x2C, +0x30, in this order).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct W7Zero10 {
    s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30;
    ~W7Zero10() {
        w0 = 0;
        w4 = 0;
        w8 = 0;
        wC = 0;
        w18 = 0;
        w1C = 0;
        w10 = 0;
        w14 = 0;
        w2C = 0;
        w30 = 0;
    }
};
struct CD_@SELF@ {
    W7Zero10 m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
