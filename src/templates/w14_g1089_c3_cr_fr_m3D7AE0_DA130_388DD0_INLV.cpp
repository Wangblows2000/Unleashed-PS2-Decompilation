// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body:
// func_@A3@(this); func_@A4@(this); func_@A9@(this); then decrement the global count D_@A1@ and, if
// the global object pointer D_@A2@ is set and the count reached zero, set bit 0 of its u16 at +4 and
// clear it; then the shared-flag release (u8 flag at +@N0@; global count D_@A5@;
// func_000FAF80(&D_@A6@) at zero; global u8 D_@A7@ cleared; flag cleared). Members (out of line, flags
// -1; classes fixed by address): CD_003D7AE0 at +@N1@, CD_000DA130 at +@N2@, CD_00388DD0 at +@N3@, an
// object of class C_0084A2C0 (vptr after its data, inline empty destructor). Class names are
// placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
extern "C" void func_@A9@(void* self);
struct UnkObj_@SELF@ {
    u32 unk0;
    u16 flags;
};
extern s32 D_@A1@;
extern UnkObj_@SELF@* D_@A2@;
extern s32 D_@A5@;
extern u8 D_@A6@[];
extern u8 D_@A7@;
extern "C" void func_000FAF80(void* p);
#ifndef DEF_C_0084A2C0
#define DEF_C_0084A2C0
struct C_0084A2C0 {
    u8 unk0[@N5@ - @N4@];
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
#ifndef DEF_CD_00388DD0
#define DEF_CD_00388DD0
struct CD_00388DD0 { u8 d[4]; ~CD_00388DD0(); };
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
    u8 pad0[@N0@ - 0x4C];
    u8 flag;
#if @N1@ - (@N0@ + 1) > 0
    u8 pad1[@N1@ - (@N0@ + 1)];
#endif
    CD_003D7AE0 m0;
#if @N2@ - (@N1@ + 4) > 0
    u8 pad2[@N2@ - (@N1@ + 4)];
#endif
    CD_000DA130 m1;
#if @N3@ - (@N2@ + 4) > 0
    u8 pad3[@N3@ - (@N2@ + 4)];
#endif
    CD_00388DD0 m2;
#if @N4@ - (@N3@ + 4) > 0
    u8 pad4[@N4@ - (@N3@ + 4)];
#endif
    C_0084A2C0 m3;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A3@(this);
    func_@A4@(this);
    func_@A9@(this);
    --D_@A1@;
    if (D_@A2@ && D_@A1@ == 0) {
        D_@A2@->flags |= 1;
        D_@A2@ = 0;
    }
    if (flag) {
        if (D_@A5@ > 0) {
            if (--D_@A5@ == 0) {
                func_000FAF80(D_@A6@);
                D_@A7@ = 0;
            }
            flag = 0;
        }
    }
}
