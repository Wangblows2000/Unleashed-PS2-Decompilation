// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) with two polymorphic bases whose destructors
// are out of line (flags 0): CD_@A1@ at +0 (vptr at +0, destructor plus 3 more virtual functions, so the primary
// sub-table is 0x18 bytes) and CD_@A2@ at +@N0@ (vptr at +@N1@ absolute). User body: virtual slot 1 on this.
// Class names are placeholders (C_<vtable address>, CD_<destructor address>); virtual names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    u8 unk1[@N0@ - 4];
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
#if @N1@ - @N0@ > 0
    u8 unk0[@N1@ - @N0@];
#endif
    virtual ~CD_@A2@();
};
#endif
struct C_@A0@ : CD_@A1@, CD_@A2@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    unk_v1();
}
