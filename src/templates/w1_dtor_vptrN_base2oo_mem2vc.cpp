// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A2@ (vtable @A2@, inline destructor) :
// CD_@A3@ (destructor out of line, flags 0); @N0@ bytes of data precede the vptr at @N0@. C_@A0@ owns two members
// with inline empty virtual destructors: C_@A1@ at @N1@ (vptr at @N2@) and C_@A4@ at @N3@ (vptr at @N4@).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A3@();
};
#endif
struct C_@A2@ : CD_@A3@ {
    virtual ~C_@A2@() {}
};
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if @N2@ - @N1@ > 0
    u8 unk0[@N2@ - @N1@];
#endif
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if @N4@ - @N3@ > 0
    u8 unk0[@N4@ - @N3@];
#endif
    virtual ~C_@A4@() {}
};
#endif
struct C_@A0@ : C_@A2@ {
#if @N1@ - @N0@ - 4 > 0
    u8 pad0[@N1@ - @N0@ - 4];
#endif
    C_@A1@ m0;
#if @N3@ - @N2@ - 4 > 0
    u8 pad1[@N3@ - @N2@ - 4];
#endif
    C_@A4@ m1;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
