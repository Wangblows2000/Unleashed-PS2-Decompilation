// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose only destructible member, at +@N0@, has an
// inline empty destructor and an out-of-line base destructor CD_@A0@ (called with flags 0 after a null check
// of the member address). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ {
    s32 unk0;
    ~CD_@A0@();
};
struct W7Wrap_@A0@ : CD_@A0@ {
    ~W7Wrap_@A0@() {}
};
#endif
struct CD_@SELF@ {
    u8 pad0[@N0@];
    W7Wrap_@A0@ m1;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
