// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@ (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: virtual slot 26
// at vtable offset 0x70 on this (declared here as unk_v23; C_@A0@ adds virtual functions after the base). Members: C_0084A2C0 (16 bytes, vptr +0xC, inline empty
// destructor) at +0x1C0; array of 4 x 16-byte CD_@A2@ at +0x1D0 (__destroy_arr). Offsets fixed. Class names are
// placeholders; virtual names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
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
#ifndef DEF_C_0084A2C0
#define DEF_C_0084A2C0
struct C_0084A2C0 {
    u8 unk0[0xC];
    virtual ~C_0084A2C0() {}
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ { u8 d[16]; ~CD_@A2@(); };
#endif
struct C_@A0@ : CD_@A1@ {
    u8 pad0[0x1C0 - 0x4C];
    C_0084A2C0 v;
    CD_@A2@ arr[4];
    virtual ~C_@A0@();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
};
C_@A0@::~C_@A0@() {
    unk_v23();
}
