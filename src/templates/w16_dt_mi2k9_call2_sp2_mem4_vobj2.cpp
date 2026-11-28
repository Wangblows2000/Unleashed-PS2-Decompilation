// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A8@ (out of line, flags 0; bases UnkP
// vptr 0x1C / UnkQ vptr 0x48 as in w14_dt_mi2k9_base1oo_flagrel_meminl_memoo). Body: func_@A1@(this);
// func_@A2@(&m4b0); word +0xE8 = 0. Members: boost::shared_ptr +0xD0 and +0xD8; three CD_@A3@ (0x140 bytes, out of
// line) at +0xF0, +0x230, +0x370; CD_@A4@ +0x4B0 (out of line); two C_@A5@ (16 bytes, vptr +0xC, inline empty
// virtual destructor) at +0x510 and +0x520. Roles TENTATIVE.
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
extern "C" void func_@A1@(void* p);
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
struct CD_@A3@ {
    u32 unk[0x50];
    ~CD_@A3@();
};
struct CD_@A4@ {
    u32 unk[0x18];
    ~CD_@A4@();
};
extern "C" void func_@A2@(CD_@A4@* p);
#ifndef DEF_W16_C_@A5@
#define DEF_W16_C_@A5@
struct C_@A5@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A5@() {}
};
#endif
struct C_@A0@ : CD_@A8@ {
    u8 pad0[0xD0 - 0x4C];
    W16SharedPtr sp0;
    W16SharedPtr sp1;
    u32 unkE0;
    u32 unkE4;
    u32 unkE8;
    u32 unkEC;
    CD_@A3@ a;
    CD_@A3@ b;
    CD_@A3@ c;
    CD_@A4@ d;
    C_@A5@ v0;
    C_@A5@ v1;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A1@(this);
    func_@A2@(&d);
    unkE8 = 0;
}
