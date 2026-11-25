// Family template: MW C++ virtual destructor of C_@A0@ : C_@A1@ (inline empty base destructor, vptr at +0) with a
// member at +@N0@ that has two nested inline destructor levels whose inner class derives from CD_@A2@ (out of line,
// flags 0). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ { s32 unk0; ~CD_@A2@(); };
#endif
struct W7Inner_@A2@ : CD_@A2@ {
    ~W7Inner_@A2@() {}
};
struct W7Outer_@A2@ {
    W7Inner_@A2@ i;
    ~W7Outer_@A2@() {}
};
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    W7Outer_@A2@ m;
};
C_@A0@::~C_@A0@() {}
