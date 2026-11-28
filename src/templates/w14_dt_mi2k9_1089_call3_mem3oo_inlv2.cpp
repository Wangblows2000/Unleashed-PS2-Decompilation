// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: func_@A3@(this); func_@A4@(this); func_@A7@(this).
// Members (out of line, flags -1): CD_@A1@ at +0x1B4, CD_@A2@ at +0x1D4, CD_@A5@ at +0x1EC; and
// C_@A6@ at +0x200 and +0x210 (vptr +0xC, inline empty destructor). Offsets fixed. Class names are
// placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
extern "C" void func_@A7@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[0x1D4 - 0x1B4];
    ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    u8 unk0[0x1EC - 0x1D4];
    ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A6@
#define DEF_C_@A6@
struct C_@A6@ {
    u8 unk0[0xC];
    virtual ~C_@A6@() {}
};
#endif
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ {
    u32 unk0;
    ~CD_@A5@();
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
#ifndef DEF_CD_001089E0
#define DEF_CD_001089E0
struct CD_001089E0 : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_001089E0();
};
#endif
struct C_@A0@ : CD_001089E0 {
    u8 pad0[0x1B4 - 0x4C];
    CD_@A1@ m0;
    CD_@A2@ m1;
    CD_@A5@ m2;
    u8 pad1[0x200 - 0x1F0];
    C_@A6@ m3;
    C_@A6@ m4;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A3@(this);
    func_@A4@(this);
    func_@A7@(this);
}
