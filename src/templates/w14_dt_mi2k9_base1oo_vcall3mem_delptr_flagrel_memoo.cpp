// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A5@ (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: virtual slot 1
// on the polymorphic objects at +@N0@, +@N1@, +@N2@; if the owning pointer at +@N4@ is set, delete it (class
// CD_@A6@, destructor out of line) and clear it; then the shared-flag release (u8 flag at +@N3@; global count
// D_@A1@; func_@A4@(&D_@A2@) at zero; global u8 D_@A3@ cleared; flag cleared). Member at +@N5@ of class CD_@A7@
// (out of line, flags -1). Class names are placeholders; virtual names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern s32 D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@;
extern "C" void func_@A4@(void* p);
struct UnkM_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
};
#ifndef DEF_CD_@A6@
#define DEF_CD_@A6@
struct CD_@A6@ {
    u32 unk0;
    ~CD_@A6@();
};
#endif
#ifndef DEF_CD_@A7@
#define DEF_CD_@A7@
struct CD_@A7@ {
    u32 unk0;
    ~CD_@A7@();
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
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A5@();
};
#endif
struct C_@A0@ : CD_@A5@ {
    u8 padA[@N0@ - 0x4C];
    UnkM_@SELF@ m0;
    u8 padB[@N1@ - @N0@ - 4];
    UnkM_@SELF@ m1;
    u8 padC[@N2@ - @N1@ - 4];
    UnkM_@SELF@ m2;
    u8 padD[@N3@ - @N2@ - 4];
    u8 flag;
    u8 padE[@N4@ - @N3@ - 1];
    CD_@A6@* p;
    u8 padF[@N5@ - @N4@ - 4];
    CD_@A7@ m;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    m0.unk_v1();
    m1.unk_v1();
    m2.unk_v1();
    if (p) {
        delete p;
        p = 0;
    }
    if (flag) {
        if (D_@A1@ > 0) {
            if (--D_@A1@ == 0) {
                func_@A4@(D_@A2@);
                D_@A3@ = 0;
            }
            flag = 0;
        }
    }
}
