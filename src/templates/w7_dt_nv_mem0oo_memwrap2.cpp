// Family template: MW C++ non-virtual destructor of CD_@SELF@ with members: CD_@A1@ at +0 (out-of-line destructor,
// flags -1) and, at +@N0@, a member with two nested inline destructor levels whose inner class derives from
// CD_@A0@ (out-of-line destructor, flags 0). Deleting path calls operator delete (__dl__FPv). Placeholder names.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ {
    s32 unk0;
    ~CD_@A0@();
};
#endif
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    s32 unk0;
    ~CD_@A1@();
};
#endif
struct W7Inner_@A0@ : CD_@A0@ {
    ~W7Inner_@A0@() {}
};
struct W7Outer_@A0@ {
    W7Inner_@A0@ i;
    ~W7Outer_@A0@() {}
};
struct CD_@SELF@ {
    CD_@A1@ m0;
    u8 pad[@N0@ - 4];
    W7Outer_@A0@ m1;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
