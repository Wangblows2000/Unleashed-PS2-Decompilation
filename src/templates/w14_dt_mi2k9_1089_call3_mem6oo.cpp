// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: func_@A5@(this);
// func_@A6@(this); func_@A7@(this). Members (out of line, flags -1): CD_@A1@, CD_@A2@, CD_@A3@ at +@N0@/@N1@/@N2@,
// then CD_@A1@, CD_@A2@, CD_@A4@ at +@N3@/@N4@/@N5@. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#define W14PAD(n) (((n) > 0) ? (n) : 1)
extern "C" void func_@A5@(void* self);
extern "C" void func_@A6@(void* self);
extern "C" void func_@A7@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[@N1@ - @N0@];
    ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    u8 unk0[@N2@ - @N1@];
    ~CD_@A2@();
};
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    u32 unk0;
    ~CD_@A3@();
};
#endif
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ {
    u32 unk0;
    ~CD_@A4@();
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
    u8 pad0[@N0@ - 0x4C];
    CD_@A1@ m0;
    CD_@A2@ m1;
    CD_@A3@ m2;
    u8 pad1[W14PAD(@N3@ - @N2@ - 4)];
    CD_@A1@ m3;
    CD_@A2@ m4;
    CD_@A4@ m5;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A5@(this);
    func_@A6@(this);
    func_@A7@(this);
}
