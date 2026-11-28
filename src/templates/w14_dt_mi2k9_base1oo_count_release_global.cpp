// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: decrement the
// global count D_@A1@; if the global object pointer D_@A2@ is set and the count reached zero, set bit 0 of its
// u16 at +4 and clear the pointer. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct UnkObj_@SELF@ {
    u32 unk0;
    u16 flags;
};
extern s32 D_@A1@;
extern UnkObj_@SELF@* D_@A2@;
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
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    --D_@A1@;
    if (D_@A2@ && D_@A1@ == 0) {
        D_@A2@->flags |= 1;
        D_@A2@ = 0;
    }
}
