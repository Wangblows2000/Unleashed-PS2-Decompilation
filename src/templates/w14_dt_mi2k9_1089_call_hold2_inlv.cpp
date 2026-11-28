// Family template (offsets fixed): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line,
// flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body:
// func_@A1@(this). Members: +0x1C0 a holder (inline destructor) with two objects of class C_@A2@ (16 bytes, vptr
// +0xC, inline empty destructor) at +0x10 and +0x20; +0x200 a holder with one C_@A2@ at +0. Class names are
// placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A1@(void* self);
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
    u8 unk0[0xC];
    virtual ~C_@A2@() {}
};
#endif
struct UnkW1_@SELF@ {
    u8 unk0[0x10];
    C_@A2@ a;
    C_@A2@ b;
    u8 unk30[0x10];
    ~UnkW1_@SELF@() {}
};
struct UnkW2_@SELF@ {
    C_@A2@ a;
    ~UnkW2_@SELF@() {}
};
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
#ifndef DEF_CD_001089E0
#define DEF_CD_001089E0
struct CD_001089E0 : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_001089E0();
};
#endif
struct C_@A0@ : CD_001089E0 {
    u8 pad0[0x1C0 - 0x4C];
    UnkW1_@SELF@ w1;
    UnkW2_@SELF@ w2;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A1@(this);
}
