// Family template (ENM_NIGH layout, offsets fixed): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@
// (out of line, flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)).
// User body: func_@A2@(this); func_@A3@(this); shared-flag release (u8 flag at +0x990; global count D_@A4@;
// func_008D7790(&D_@A5@) at zero; global u8 D_@A6@ cleared; flag cleared). Members: boost::shared_ptr-like pair at
// +0xA10; ten C_00866548 objects (16 bytes, vptr +0xC, inline empty destructor) at +0xA70..+0xB00; CD_00405C70 at
// +0xC28 and CD_0041BB40 at +0xC30 (out of line, flags -1); C_@A7@ (vptr +0, inline empty destructor) : CD_008E44F0
// (out of line, flags 0) at +0xC3C; a holder at +0xCB0 with a C_00866548 at +0x20; CD_00388DD0 at +0xCE0 and
// CD_002F6F40 at +0xCF0 (out of line, flags -1). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(void* self);
extern s32 D_@A4@;
extern u8 D_@A5@[];
extern u8 D_@A6@;
extern "C" void func_008D7790(void* p);
#ifndef DEF_W14_SP_COUNTED_BASE
#define DEF_W14_SP_COUNTED_BASE
struct W14SpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~W14SpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) {
            destroy();
        }
    }
};
struct W14SharedCount {
    W14SpCountedBase* pi_;
    ~W14SharedCount() {
        if (pi_ != 0) {
            pi_->release();
        }
    }
};
#endif
struct W14Sp_@SELF@ {
    void* px;
    W14SharedCount pn;
};
#ifndef DEF_C_00866548
#define DEF_C_00866548
struct C_00866548 {
    u8 unk0[0xC];
    virtual ~C_00866548() {}
};
#endif
struct UnkH_@SELF@ {
    u8 unk0[0x20];
    C_00866548 v;
    ~UnkH_@SELF@() {}
};
#ifndef DEF_CD_008E44F0
#define DEF_CD_008E44F0
struct CD_008E44F0 {
    virtual ~CD_008E44F0();
};
#endif
#ifndef DEF_C_@A7@
#define DEF_C_@A7@
struct C_@A7@ : CD_008E44F0 {
    virtual ~C_@A7@() {}
};
#endif
struct CD_00405C70 { u8 d[8]; ~CD_00405C70(); };
struct CD_0041BB40 { u8 d[0xC]; ~CD_0041BB40(); };
struct CD_00388DD0 { u8 d[0x10]; ~CD_00388DD0(); };
struct CD_002F6F40 { u32 d; ~CD_002F6F40(); };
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
    u8 pad0[0x990 - 0x4C];
    u8 flag;
    u8 pad1[0xA10 - 0x991];
    W14Sp_@SELF@ sp;
    u8 pad2[0xA70 - 0xA18];
    C_00866548 v0;
    C_00866548 v1;
    C_00866548 v2;
    C_00866548 v3;
    C_00866548 v4;
    C_00866548 v5;
    C_00866548 v6;
    C_00866548 v7;
    C_00866548 v8;
    C_00866548 v9;
    u8 pad3[0xC28 - 0xB10];
    CD_00405C70 m0;
    CD_0041BB40 m1;
    C_@A7@ mi;
    u8 pad4[0xCB0 - 0xC40];
    UnkH_@SELF@ h;
    CD_00388DD0 m2;
    CD_002F6F40 m3;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
    func_@A3@(this);
    if (flag) {
        if (D_@A4@ > 0) {
            if (--D_@A4@ == 0) {
                func_008D7790(D_@A5@);
                D_@A6@ = 0;
            }
            flag = 0;
        }
    }
}
