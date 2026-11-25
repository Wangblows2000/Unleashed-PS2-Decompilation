// Family template: empty non-virtual destructor of CD_@SELF@ : (inline, empty, non-virtual intermediate
// base) : CD_@A0@, whose destructor is out of line at @A0@ (called with flags 0 = base subobject). No vptr.
// Placeholder classes are named after their destructor addresses (CD_<address>).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ {
    s32 unk0;
    ~CD_@A0@();
};
#endif
struct UnkMid_@SELF@ : CD_@A0@ {
    ~UnkMid_@SELF@() {}
};
struct CD_@SELF@ : UnkMid_@SELF@ {
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
