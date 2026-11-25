// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) with a user body that clears the
// word at +@N1@; member at +@N0@ of class C_@A1@ (vtable @A1@, inline destructor) whose base destructor CD_@A2@ is
// out of line (called with flags 0 after a null check of the member address).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    virtual ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
    virtual ~C_@A1@() {}
};
#endif
struct C_@A0@ {
    virtual ~C_@A0@();
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    C_@A1@ m;
#if @N1@ - @N0@ - 4 > 0
    u8 pad1[@N1@ - @N0@ - 4];
#endif
    s32 w;
};
C_@A0@::~C_@A0@() {
    w = 0;
}
