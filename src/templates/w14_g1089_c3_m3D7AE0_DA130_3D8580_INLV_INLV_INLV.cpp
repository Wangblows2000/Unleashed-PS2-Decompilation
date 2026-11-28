// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body:
// func_@A3@(this); func_@A4@(this); func_@A9@(this). Members (out of line, flags -1; classes fixed by
// address): CD_003D7AE0 at +@N1@, CD_000DA130 at +@N2@, CD_003D8580 at +@N3@, an object of class
// C_0084A2C0 (vptr after its data, inline empty destructor), an object of class C_0084A2C0 (vptr after
// its data, inline empty destructor), an object of class C_0084A2C0 (vptr after its data, inline empty
// destructor). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
extern "C" void func_@A9@(void* self);
#ifndef DEF_C_0084A2C0
#define DEF_C_0084A2C0
struct C_0084A2C0 {
    u8 unk0[@N5@ - @N4@];
    virtual ~C_0084A2C0() {}
};
#endif
#ifndef DEF_C_0084A2C0
#define DEF_C_0084A2C0
struct C_0084A2C0 {
    u8 unk0[@N7@ - @N6@];
    virtual ~C_0084A2C0() {}
};
#endif
#ifndef DEF_C_0084A2C0
#define DEF_C_0084A2C0
struct C_0084A2C0 {
    u8 unk0[@N9@ - @N8@];
    virtual ~C_0084A2C0() {}
};
#endif
#ifndef DEF_CD_003D7AE0
#define DEF_CD_003D7AE0
struct CD_003D7AE0 { u8 d[4]; ~CD_003D7AE0(); };
#endif
#ifndef DEF_CD_000DA130
#define DEF_CD_000DA130
struct CD_000DA130 { u8 d[4]; ~CD_000DA130(); };
#endif
#ifndef DEF_CD_003D8580
#define DEF_CD_003D8580
struct CD_003D8580 { u8 d[4]; ~CD_003D8580(); };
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
#if @N1@ - 0x4C > 0
    u8 pad1[@N1@ - 0x4C];
#endif
    CD_003D7AE0 m0;
#if @N2@ - (@N1@ + 4) > 0
    u8 pad2[@N2@ - (@N1@ + 4)];
#endif
    CD_000DA130 m1;
#if @N3@ - (@N2@ + 4) > 0
    u8 pad3[@N3@ - (@N2@ + 4)];
#endif
    CD_003D8580 m2;
#if @N4@ - (@N3@ + 4) > 0
    u8 pad4[@N4@ - (@N3@ + 4)];
#endif
    C_0084A2C0 m3;
#if @N6@ - (@N5@ + 4) > 0
    u8 pad5[@N6@ - (@N5@ + 4)];
#endif
    C_0084A2C0 m4;
#if @N8@ - (@N7@ + 4) > 0
    u8 pad6[@N8@ - (@N7@ + 4)];
#endif
    C_0084A2C0 m5;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A3@(this);
    func_@A4@(this);
    func_@A9@(this);
}
