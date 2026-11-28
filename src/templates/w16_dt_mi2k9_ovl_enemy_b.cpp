// Family template (variant b of w16_dt_mi2k9_ovl_enemy_a): MW C++ virtual destructor of C_@A0@ (vtable @A0@) :
// CD_@A8@ (out of line, flags 0; bases UnkP vptr 0x1C / UnkQ vptr 0x48). Body: `if (p844) { delete p844; p844 = 0; }`
// (CD_@A1@ out of line); intrusive release of p630; func_@A10@(this, &w828, 2, 0); func_@A11@(this, 2); shared-flag
// release (u8 flag +0x590; count D_@A2@; func_@A3@(D_@A4@) at zero; u8 D_@A5@ cleared). Members:
// boost::shared_ptr +0x598; C_@A6@ : CD_@A7@ at +0x5A0; C_@A9@ (16 bytes, vptr +0xC) at +0x600, +0x610, +0x7E0,
// +0x800, +0x810. Roles TENTATIVE.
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
extern s32 D_@A2@;
extern u8 D_@A4@[];
extern u8 D_@A5@;
extern "C" void func_@A3@(void* p);
extern "C" void func_@A10@(void* self, void* p, s32 a, s32 b);
extern "C" void func_@A11@(void* self, s32 a);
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
struct CD_@A1@ {
    u32 unk0;
    ~CD_@A1@();
};
struct W16Ref_@SELF@ {
    virtual ~W16Ref_@SELF@();
    u16 active;
    s16 count;
    void release() {
        if (active) {
            if (--count == 0) delete this;
        }
    }
};
#ifndef DEF_CD_@A7@
#define DEF_CD_@A7@
struct CD_@A7@ {
    virtual ~CD_@A7@();
};
#endif
#ifndef DEF_C_@A6@
#define DEF_C_@A6@
struct C_@A6@ : CD_@A7@ {
    virtual ~C_@A6@() {}
};
#endif
#ifndef DEF_W16_C_@A9@
#define DEF_W16_C_@A9@
struct C_@A9@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A9@() {}
};
#endif
struct C_@A0@ : CD_@A8@ {
    u8 pad0[0x590 - 0x4C];
    u8 flag;
    u8 pad1[7];
    W16SharedPtr sp;
    C_@A6@ m;
    u8 pad2[0x600 - 0x5A4];
    C_@A9@ v0;
    C_@A9@ v1;
    u8 pad620[0x10];
    W16Ref_@SELF@* p630;
    u8 pad3[0x7E0 - 0x634];
    C_@A9@ v2;
    u8 pad4[0x10];
    C_@A9@ v3;
    C_@A9@ v4;
    u8 pad5[0x828 - 0x820];
    u32 w828;
    u8 pad6[0x844 - 0x82C];
    CD_@A1@* p844;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (p844) {
        delete p844;
        p844 = 0;
    }
    if (p630) p630->release();
    func_@A10@(this, &w828, 2, 0);
    func_@A11@(this, 2);
    if (flag) {
        if (D_@A2@ > 0) {
            if (--D_@A2@ == 0) {
                func_@A3@(D_@A4@);
                D_@A5@ = 0;
            }
            flag = 0;
        }
    }
}
