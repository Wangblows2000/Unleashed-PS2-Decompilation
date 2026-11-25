// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 (inline destructor) contains a
// sub-object at +@N0@ with an out-of-line destructor CD_@A0@ (called with flags -1).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ {
    s32 unk0;
    ~CD_@A0@();
};
#endif
struct W7Holder_@A0@ {
    u8 pad0[@N0@];
    CD_@A0@ sub;
    ~W7Holder_@A0@() {}
};
struct CD_@SELF@ {
    W7Holder_@A0@ m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
