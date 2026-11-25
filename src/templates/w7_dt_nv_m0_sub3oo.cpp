// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 (inline destructor) holds three
// sub-objects with out-of-line destructors (flags -1): CD_@A2@ at +0, CD_@A1@ at +@N0@, CD_@A0@ at +@N1@.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ { s32 unk0; ~CD_@A0@(); };
#endif
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ { s32 unk0; ~CD_@A1@(); };
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ { s32 unk0; ~CD_@A2@(); };
#endif
struct W7Holder3 {
    CD_@A2@ a;
    u8 pad1[@N0@ - 4];
    CD_@A1@ b;
    u8 pad2[@N1@ - @N0@ - 4];
    CD_@A0@ c;
    ~W7Holder3() {}
};
struct CD_@SELF@ {
    W7Holder3 m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
