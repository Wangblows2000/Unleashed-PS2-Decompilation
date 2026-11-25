// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A1@ (inline destructor) : CD_001089E0
// (out of line, flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr
// 0x48)). The inline C_@A1@ destructor body: func_00109270(this); func_00108F90(this); func_003D7F00(&m224);
// for i < 2: func_000DA190(&b[i]); func_003D7B40(&a[i]); then the shared-flag release (u8 flag at +0x170,
// global count D_@A2@, func_000FAF80(&D_@A3@) when it reaches zero, global u8 D_@A4@ cleared). Members of
// C_@A1@: CD_003D7EA0 at +0x224 (flags -1), arrays of 2 x 0x18-byte CD_000DA130 at +0x1F4 and 2 x 0x20-byte
// CD_003D7AE0 at +0x1B4 (__destroy_arr). The callees are fixed by address (identical in every member).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_00109270(void* self);
extern "C" void func_00108F90(void* self);
extern "C" void func_003D7F00(void* p);
extern "C" void func_000DA190(void* p);
extern "C" void func_003D7B40(void* p);
extern "C" void func_000FAF80(void* p);
extern s32 D_@A2@;
extern u8 D_@A3@[];
extern u8 D_@A4@;
#ifndef DEF_CD_003D7EA0
#define DEF_CD_003D7EA0
struct CD_003D7EA0 { s32 unk0; ~CD_003D7EA0(); };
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
#ifndef DEF_CD_001089E0
#define DEF_CD_001089E0
struct CD_001089E0 : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_001089E0();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_001089E0 {
    u8 pad0[0x170 - 0x4C];
    u8 flag;
    u8 pad1[0x1B4 - 0x171];
    CD_003D7AE0 a[2];
    CD_000DA130 b[2];
    CD_003D7EA0 m224;
    virtual ~C_@A1@() {
        func_00109270(this);
        func_00108F90(this);
        func_003D7F00(&m224);
        for (u32 i = 0; i < 2; i++) {
            func_000DA190(&b[i]);
            func_003D7B40(&a[i]);
        }
        if (flag) {
            if (D_@A2@ > 0) {
                if (--D_@A2@ == 0) {
                    func_000FAF80(D_@A3@);
                    D_@A4@ = 0;
                }
                flag = 0;
            }
        }
    }
};
#endif
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
