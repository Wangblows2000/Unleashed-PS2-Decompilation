// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@ (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: virtual slot 1
// on the member at +@N2@, then clear the words at +@N0@ and +@N1@. Member at +@N2@ of class CD_@A2@ (polymorphic,
// vptr +0, destructor out of line, flags -1). Class names are placeholders; virtual names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    virtual ~CD_@A2@();
    virtual void unk_v1();
};
#endif
struct UnkP_@SELF@ {
    u8 unk0[0x1C];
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
    u8 unk1[0x28];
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
struct C_@A0@ : CD_@A1@ {
    u8 pad0[@N0@ - 0x4C];
    u32 w0;
#if @N1@ - @N0@ - 4 > 0
    u8 pad1[@N1@ - @N0@ - 4];
#endif
    u32 w1;
#if @N2@ - @N1@ - 4 > 0
    u8 pad2[@N2@ - @N1@ - 4];
#endif
    CD_@A2@ m;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    m.unk_v1();
    w0 = 0;
    w1 = 0;
}
