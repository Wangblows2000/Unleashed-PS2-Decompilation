// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A2@ (inline destructor: func_@A3@(this);
// members CD_@A4@ at +@N0@, CD_@A5@ at +@N1@, CD_@A6@ at +@N2@, out of line, flags -1) : CD_@A1@ (out of line, flags
// 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). Class names are
// placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A3@(void* self);
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ { u8 d[@N1@ - @N0@]; ~CD_@A4@(); };
#endif
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ { u8 d[@N2@ - @N1@]; ~CD_@A5@(); };
#endif
#ifndef DEF_CD_@A6@
#define DEF_CD_@A6@
struct CD_@A6@ { u32 d; ~CD_@A6@(); };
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
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ : CD_@A1@ {
    u8 pad0[@N0@ - 0x4C];
    CD_@A4@ m0;
    CD_@A5@ m1;
    CD_@A6@ m2;
    virtual ~C_@A2@() { func_@A3@(this); }
};
#endif
struct C_@A0@ : C_@A2@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
