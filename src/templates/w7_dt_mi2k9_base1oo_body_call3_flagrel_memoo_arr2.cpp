// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vtable @A0@) deriving from CD_@A1@
// (destructor out of line, flags 0), which has two polymorphic bases: UnkP (vptr at 0x1C, destructor plus 9 more
// virtual functions, primary sub-table 0x30 bytes) and UnkQ (vptr at 0x48). User body: func_@A2@(this);
// func_@A3@(this); func_@A4@(this); then, if the u8 flag at +0x170 is set and the global count D_@A5@ is positive:
// decrement it, and when it reaches zero call func_@A6@(&D_@A7@) and clear the global u8 D_@A8@; clear the flag.
// Members: CD_@A9@ at +0x224 (flags -1), arrays of 2 x 0x18-byte CD_000DA130 at +0x1F4 and 2 x 0x20-byte
// CD_003D7AE0 at +0x1B4 (__destroy_arr; element destructors fixed by address). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
extern s32 D_@A5@;
extern "C" void func_@A6@(void* p);
extern u8 D_@A7@[];
extern u8 D_@A8@;
#ifndef DEF_CD_@A9@
#define DEF_CD_@A9@
struct CD_@A9@ { s32 unk0; ~CD_@A9@(); };
#endif
#ifndef DEF_CD_000DA130
#define DEF_CD_000DA130
struct CD_000DA130 { u8 d[0x18]; ~CD_000DA130(); };
#endif
#ifndef DEF_CD_003D7AE0
#define DEF_CD_003D7AE0
struct CD_003D7AE0 { u8 d[0x20]; ~CD_003D7AE0(); };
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
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    u8 pad0[0x170 - 0x4C];
    u8 flag;
    u8 pad1[0x1B4 - 0x171];
    CD_003D7AE0 a[2];
    CD_000DA130 b[2];
    CD_@A9@ m;
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
    func_@A3@(this);
    func_@A4@(this);
    if (flag) {
        if (D_@A5@ > 0) {
            if (--D_@A5@ == 0) {
                func_@A6@(D_@A7@);
                D_@A8@ = 0;
            }
            flag = 0;
        }
    }
}
