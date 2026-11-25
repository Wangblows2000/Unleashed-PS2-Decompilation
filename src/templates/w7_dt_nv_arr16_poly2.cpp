// Family template (single layout): MW C++ non-virtual destructor of CD_@SELF@ with an array of 16 x 0x10-byte
// CD_@A1@ at +0 (__destroy_arr) and polymorphic members C_@A0@ at +0x160 and +0x170 (inline empty destructors,
// vptr at +0xC inside). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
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
    CD_@A1@ a[16];
    u8 pad0[0x60];
    C_@A0@ m160;
    C_@A0@ m170;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
