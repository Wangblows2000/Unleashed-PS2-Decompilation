// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 is of polymorphic class C_@A0@
// (vtable @A0@, vptr at +@N0@, inline empty destructor: only the vptr store remains).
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
struct CD_@SELF@ {
    C_@A0@ m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
