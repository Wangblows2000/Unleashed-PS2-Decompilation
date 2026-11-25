// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) deriving from CD_@A1@ (destructor out of
// line, flags 0), which has two polymorphic bases: UnkP (@N0@ bytes of data, vptr at @N0@, 9 virtual functions
// after the destructor, so the primary sub-table is 0x30 bytes) and UnkQ (vptr at @N1@). The destructor stores the
// primary vtable at @N0@ and the secondary sub-table (same vtable object, +0x30) at @N1@.
// Body: 0 call(s) func_X(this); one member with an out-of-line destructor at @N2@.
// Class names are placeholders (C_<vtable address>, CD_<destructor address>); virtual names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct UnkP_@SELF@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~UnkP_@SELF@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
#if (@N1@) - (@N0@ + 4) > 0
    u8 unk1[(@N1@) - (@N0@ + 4)];
#endif
};
struct UnkQ_@SELF@ {
    virtual ~UnkQ_@SELF@();
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    s32 unk0;
    ~CD_@A2@();
};
#endif
struct C_@A0@ : CD_@A1@ {
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad[(@N2@) - (@N1@ + 4)];
#endif
    CD_@A2@ m0;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
