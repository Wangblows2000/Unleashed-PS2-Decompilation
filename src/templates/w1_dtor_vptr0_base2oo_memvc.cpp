// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0x0) : C_@A2@ (vtable @A2@,
// inline destructor) : CD_@A3@ (destructor out of line, called with flags 0). C_@A0@ owns a member at @N0@
// of class C_@A1@ (@N1@ - @N0@ bytes of data, then its vptr; inline empty virtual destructor).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    virtual ~CD_@A3@();
};
#endif
struct C_@A2@ : CD_@A3@ {
    virtual ~C_@A2@() {}
};
struct C_@A1@ {
    u8 unk0[@N1@ - @N0@];
    virtual ~C_@A1@() {}
};
struct C_@A0@ : C_@A2@ {
#if @N0@ - 4 > 0
    u8 pad[@N0@ - 4];
#endif
    C_@A1@ m0;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
