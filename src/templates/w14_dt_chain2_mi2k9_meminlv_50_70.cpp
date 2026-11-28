// Family template: MW C++ virtual destructor of C_@A3@ (vtable @A3@) : C_@A0@ (inline empty destructor) : CD_@A1@
// (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)), no body. Members at +0x50
// and +0x70 of class C_@A2@ (16 bytes, vptr +0xC, inline empty destructor). Class names are placeholders.
// SYMBOL: __dt__10C_@A3@Fv
#include "common.h"
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
    u8 unk0[0xC];
    virtual ~C_@A2@() {}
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
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : CD_@A1@ {
    u8 pad0[0x50 - 0x4C];
    C_@A2@ m0;
    u8 pad1[0x70 - 0x60];
    C_@A2@ m1;
    virtual ~C_@A0@() {}
};
#endif
struct C_@A3@ : C_@A0@ {
    virtual ~C_@A3@();
};
C_@A3@::~C_@A3@() {}
