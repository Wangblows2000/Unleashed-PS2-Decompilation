// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A5@ (vtable @A5@, inline destructor) :
// CD_@A8@ (out of line, flags 0; bases UnkP vptr 0x1C / UnkQ vptr 0x48 as in w14_dt_mi2k9_base1oo_flagrel_meminl_memoo).
// C_@A0@ body: shared-flag release (u8 flag at +0x140; global count D_@A1@; func_@A10@(D_@A2@) at zero; global u8
// D_@A3@ cleared; flag cleared), then func_@A4@(this); member boost::shared_ptr at +0x160. C_@A5@ body:
// func_@A4@(this); members CD_@A6@ +0x114, CD_@A7@ +0x120, CD_@A9@ +0x128 (out of line, flags -1). Roles TENTATIVE.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_W16_SP
#define DEF_W16_SP
struct W16SpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~W16SpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct W16SharedCount {
    W16SpCountedBase* pi_;
    ~W16SharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct W16SharedPtr {
    void* px;
    W16SharedCount pn;
};
struct W16HoldSp {
    W16SharedPtr sp;
};
#endif
extern s32 D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@;
extern "C" void func_@A10@(void* p);
extern "C" void func_@A4@(void* p);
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
#ifndef DEF_CD_@A8@
#define DEF_CD_@A8@
struct CD_@A8@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A8@();
};
#endif
struct CD_@A6@ {
    u32 unk[3];
    ~CD_@A6@();
};
struct CD_@A7@ {
    u32 unk[2];
    ~CD_@A7@();
};
struct CD_@A9@ {
    u32 unk[2];
    ~CD_@A9@();
};
struct C_@A5@ : CD_@A8@ {
    u8 pad0[0x114 - 0x4C];
    CD_@A6@ m1;
    CD_@A7@ m2;
    CD_@A9@ m3;
    virtual ~C_@A5@() {
        func_@A4@(this);
    }
};
struct C_@A0@ : C_@A5@ {
    u8 pad1[0x140 - 0x130];
    u8 flag;
    u8 pad2[0x160 - 0x141];
    W16SharedPtr sp;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (flag) {
        if (D_@A1@ > 0) {
            if (--D_@A1@ == 0) {
                func_@A10@(D_@A2@);
                D_@A3@ = 0;
            }
            flag = 0;
        }
    }
    func_@A4@(this);
}
