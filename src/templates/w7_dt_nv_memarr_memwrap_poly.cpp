// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a member array at +0x30 of 16 elements of 0x20
// bytes (out-of-line destructor CD_@A1@, destroyed with __destroy_arr) and a member at +0x230 (inline destructor)
// holding a polymorphic C_@A0@ at +0x240 (inline empty destructor, vptr at +0x24C).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 d[0x20];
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
struct W7Hold_@A0@ {
    u8 pad[0x10];
    C_@A0@ p;
    ~W7Hold_@A0@() {}
};
struct CD_@SELF@ {
    u8 pad0[0x30];
    CD_@A1@ a[16];
    W7Hold_@A0@ m;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
