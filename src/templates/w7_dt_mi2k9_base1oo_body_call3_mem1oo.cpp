// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) deriving from CD_@A1@ (destructor out of
// line, flags 0), which has two polymorphic bases: UnkP (vptr at @N0@, destructor plus 9 more virtual functions,
// so the primary sub-table is 0x30 bytes) and UnkQ (vptr at @N1@). User body: func_@A2@(this); func_@A3@(this);
// func_@A4@(this). Member with out-of-line destructor (flags -1): CD_@A5@ at +@N2@.
// Class names are placeholders (C_<vtable address>, CD_<destructor address>); virtual names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ { s32 unk0; ~CD_@A5@(); };
#endif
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
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    u8 pad0[@N2@ - @N1@ - 4];
    CD_@A5@ a;
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
    func_@A3@(this);
    func_@A4@(this);
}
