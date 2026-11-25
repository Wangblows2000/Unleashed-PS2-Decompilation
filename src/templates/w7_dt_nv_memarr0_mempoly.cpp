// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a member array at +0 of 3 elements of 0x10
// bytes (out-of-line destructor CD_@A1@, destroyed with __destroy_arr) and a member at +0x30 of polymorphic class
// C_@A0@ (inline empty destructor, vptr at +0xC inside). Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 d[0x10];
    ~CD_@A1@();
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
    u8 unk0[0xC];
    virtual ~C_@A0@() {}
};
#endif
struct CD_@SELF@ {
    CD_@A1@ a[3];
    C_@A0@ m;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
