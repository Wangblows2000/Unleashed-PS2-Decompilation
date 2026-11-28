// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A8@ (out of line, flags 0; bases UnkP
// vptr 0x1C / UnkQ vptr 0x48 as in w14_dt_mi2k9_base1oo_flagrel_meminl_memoo). Body: `if (sp.px)
// func_@A1@(D_@A2@, sp.px);` (D_@A2@: global pointer); intrusive release of p108 (u16 active +4, s16 count +6,
// virtual delete at zero); shared-flag release (u8 flag +0x50; count D_@A3@; func_@A4@(D_@A5@) at zero; u8
// D_@A6@ cleared). Members: M at +0x60 {N {4 words; C_@A7@ at +0x10}; C_@A7@ at +0x60 and +0x70 of M} (C_@A7@:
// 16 bytes, vptr +0xC, inline empty virtual destructor); boost::shared_ptr +0x100; CD_@A9@ +0x10C (out of line).
// Roles TENTATIVE.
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
extern void* D_@A2@;
extern s32 D_@A3@;
extern u8 D_@A5@[];
extern u8 D_@A6@;
extern "C" void func_@A1@(void* mgr, void* p);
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
#ifndef DEF_W16_C_@A7@
#define DEF_W16_C_@A7@
struct C_@A7@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A7@() {}
};
#endif
struct W16N_@SELF@ {
    u32 unk0[4];
    C_@A7@ v;
};
struct W16M_@SELF@ {
    W16N_@SELF@ n;
    u32 unk20[16];
    C_@A7@ b;
    C_@A7@ c;
};
struct CD_@A9@ {
    u32 unk0;
    ~CD_@A9@();
};
struct W16Ref4_@SELF@ {
    virtual ~W16Ref4_@SELF@();
    u16 active;
    s16 count;
    void release() {
        if (active) {
            if (--count == 0) delete this;
        }
    }
};
struct C_@A0@ : CD_@A8@ {
    u8 pad0[0x50 - 0x4C];
    u8 flag;
    u8 pad1[0x60 - 0x51];
    W16M_@SELF@ m;
    u8 pad2[0x100 - 0xE0];
    W16SharedPtr sp;
    W16Ref4_@SELF@* p108;
    CD_@A9@ d;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (sp.px) func_@A1@(D_@A2@, sp.px);
    if (p108) p108->release();
    if (flag) {
        if (D_@A3@ > 0) {
            if (--D_@A3@ == 0) {
                func_@A4@(D_@A5@);
                D_@A6@ = 0;
            }
            flag = 0;
        }
    }
}
