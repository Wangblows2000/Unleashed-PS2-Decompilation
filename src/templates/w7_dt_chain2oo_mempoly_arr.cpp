// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vptr at +0) : C_@A1@ (inline destructor,
// vptr store only) : CD_@A2@ (destructor out of line, flags 0). Members of C_@A0@: polymorphic C_@A3@ at +0xB0
// (inline empty destructor, vptr at +0xC inside) and an array of 2 x 0xC0-byte CD_@A4@ at +0xE0 (__destroy_arr).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    virtual ~CD_@A2@();
    u8 unk[0xAC];
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
    u8 unk0[0xC];
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ { u8 d[0xC0]; ~CD_@A4@(); };
#endif
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
    C_@A3@ mb0;
    u8 pad[0x20];
    CD_@A4@ a[2];
};
C_@A0@::~C_@A0@() {}
