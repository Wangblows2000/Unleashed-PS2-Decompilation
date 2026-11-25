// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) with two polymorphic bases whose destructors
// are out of line (flags 0): CD_@A1@ at +0 (vptr at +@N0@, destructor plus 9 more virtual functions, so the
// primary sub-table is 0x30 bytes) and CD_@A2@ at +@N1@ (vptr at +@N2@ absolute). User body: func_@A3@(this).
// Class names are placeholders (C_<vtable address>, CD_<destructor address>); virtual names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A3@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A1@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
#if @N1@ - @N0@ - 4 > 0
    u8 unk1[@N1@ - @N0@ - 4];
#endif
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
#if @N2@ - @N1@ > 0
    u8 unk0[@N2@ - @N1@];
#endif
    virtual ~CD_@A2@();
};
#endif
struct C_@A0@ : CD_@A1@, CD_@A2@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A3@(this);
}
