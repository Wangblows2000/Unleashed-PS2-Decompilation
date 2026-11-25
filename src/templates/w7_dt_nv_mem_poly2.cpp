// Family template: MW C++ non-virtual destructor of CD_@SELF@ with two members of polymorphic classes (inline
// empty destructors: only the vptr stores remain): C_@A0@ at +0 and C_@A1@ at +@N1@, vptrs at +@N0@ and +@N2@ (absolute).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~C_@A0@() {}
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if @N2@ - @N1@ > 0
    u8 unk0[@N2@ - @N1@];
#endif
    virtual ~C_@A1@() {}
};
#endif
struct CD_@SELF@ {
    C_@A0@ m0;
#if @N1@ - @N0@ - 4 > 0
    u8 pad[@N1@ - @N0@ - 4];
#endif
    C_@A1@ m1;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
