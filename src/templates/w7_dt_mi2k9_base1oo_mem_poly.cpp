// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) deriving from CD_@A1@ (destructor out of
// line, flags 0), which has two polymorphic bases: UnkP (vptr at @N0@, destructor plus 9 more virtual functions,
// so the primary sub-table is 0x30 bytes) and UnkQ (vptr at @N1@). Member at +@N2@ of polymorphic class C_@A2@
// (inline empty destructor, vptr at +@N3@ absolute). Class names are placeholders; virtual names unknown.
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
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
#if @N3@ - @N2@ > 0
    u8 unk0[@N3@ - @N2@];
#endif
    virtual ~C_@A2@() {}
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    u8 pad[@N2@ - @N1@ - 4];
    C_@A2@ m;
};
C_@A0@::~C_@A0@() {}
