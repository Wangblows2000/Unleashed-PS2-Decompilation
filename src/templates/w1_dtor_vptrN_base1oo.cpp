// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@ (destructor out of line, called
// with flags 0). @N0@ bytes of data precede the vptr at @N0@. Deleting path calls operator delete (__dl__FPv).
// Class names are placeholders (C_<vtable address>, CD_<destructor address>).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
