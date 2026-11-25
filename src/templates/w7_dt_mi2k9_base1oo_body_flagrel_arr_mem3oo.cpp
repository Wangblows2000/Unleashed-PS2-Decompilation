// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vtable @A0@) deriving from CD_@A1@
// (out of line, flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)).
// User body: func_@A2@(&m3AA8); shared-flag release (u8 flag at +0x3AC0, global count D_@A3@, func_@A4@(&D_@A5@)
// when it reaches zero, global u8 D_@A6@ cleared); D_@A7@ = 0. Members: array of 32 x 0x1D0-byte CD_@A8@ at +0x50
// (__destroy_arr), CD_000FD0C0 at +0x3A50, CD_000D2850 at +0x3A7C, CD_000DA130 at +0x3AA8 (flags -1).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* p);
extern s32 D_@A3@;
extern "C" void func_@A4@(void* p);
extern u8 D_@A5@[];
extern u8 D_@A6@;
extern s32 D_@A7@;
#ifndef DEF_CD_@A8@
#define DEF_CD_@A8@
struct CD_@A8@ { u8 d[0x1D0]; ~CD_@A8@(); };
#endif
struct CD_000FD0C0 { s32 unk0; ~CD_000FD0C0(); };
struct CD_000D2850 { s32 unk0; ~CD_000D2850(); };
struct CD_000DA130 { s32 unk0; ~CD_000DA130(); };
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
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    u8 pad0[4];
    CD_@A8@ a[32];
    CD_000FD0C0 m3a50;
    u8 pad1[0x28];
    CD_000D2850 m3a7c;
    u8 pad2[0x28];
    CD_000DA130 m3aa8;
    u8 pad3[0x14];
    u8 flag;
};
C_@A0@::~C_@A0@() {
    func_@A2@(&m3aa8);
    if (flag) {
        if (D_@A3@ > 0) {
            if (--D_@A3@ == 0) {
                func_@A4@(D_@A5@);
                D_@A6@ = 0;
            }
            flag = 0;
        }
    }
    D_@A7@ = 0;
}
