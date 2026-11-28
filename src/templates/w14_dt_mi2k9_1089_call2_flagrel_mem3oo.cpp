// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: func_@A3@(this); func_@A4@(this);
// then the shared-flag release (u8 flag at +@N0@; global count D_@A5@; func_@A8@(&D_@A6@) at zero; global u8
// D_@A7@ cleared; flag cleared). Members (out of line, flags -1): CD_@A1@ at +@N1@, CD_@A2@ at +@N2@,
// CD_@A9@ at +@N3@.
// Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
extern s32 D_@A5@;
extern u8 D_@A6@[];
extern u8 D_@A7@;
extern "C" void func_@A8@(void* p);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[@N2@ - @N1@];
    ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A9@
#define DEF_CD_@A9@
struct CD_@A9@ {
    u32 unk0;
    ~CD_@A9@();
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    u8 unk0[@N3@ - @N2@];
    ~CD_@A2@();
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
    u8 flag;
    u8 pad1[@N1@ - @N0@ - 1];
    CD_@A1@ m0;
    CD_@A2@ m1;
    CD_@A9@ m2;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A3@(this);
    func_@A4@(this);
    if (flag) {
        if (D_@A5@ > 0) {
            if (--D_@A5@ == 0) {
                func_@A8@(D_@A6@);
                D_@A7@ = 0;
            }
            flag = 0;
        }
    }
}
