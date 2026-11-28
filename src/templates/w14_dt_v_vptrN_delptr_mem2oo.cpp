// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, no base; vptr at +@N2@ after its data) with a
// user body: if the owning pointer at +0 is set, delete it (polymorphic class, vptr at +0x1C, virtual destructor)
// and clear it. Members: CD_@A1@ (out of line, flags -1) at +@N0@ and +@N1@. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct UnkD_@SELF@ {
    u8 unk0[0x1C];
    virtual ~UnkD_@SELF@();
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[@N1@ - @N0@];
    ~CD_@A1@();
};
#endif
struct C_@A0@ {
    UnkD_@SELF@* p;
    u8 pad0[@N0@ - 4];
    CD_@A1@ m0;
    CD_@A1@ m1;
#if @N2@ - @N1@ - (@N1@ - @N0@) > 0
    u8 pad1[@N2@ - @N1@ - (@N1@ - @N0@)];
#endif
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (p) {
        delete p;
        p = 0;
    }
}
