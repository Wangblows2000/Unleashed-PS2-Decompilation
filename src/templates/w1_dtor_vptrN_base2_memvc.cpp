// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A2@ (vtable @A2@) : C_@A3@ (vtable
// @A3@), all base destructors inline and empty; the bases hold @N0@ bytes of data before the shared vptr at
// @N0@. C_@A0@ owns a member at @N1@ of class C_@A1@ (@N2@ - @N1@ bytes of data, then its vptr; inline empty
// virtual destructor). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct C_@A3@ {
    u8 unk0[@N0@];
    virtual ~C_@A3@() {}
};
struct C_@A2@ : C_@A3@ {
    virtual ~C_@A2@() {}
};
struct C_@A1@ {
    u8 unk0[@N2@ - @N1@];
    virtual ~C_@A1@() {}
};
struct C_@A0@ : C_@A2@ {
#if @N1@ - @N0@ - 4 > 0
    u8 pad[@N1@ - @N0@ - 4];
#endif
    C_@A1@ m0;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
