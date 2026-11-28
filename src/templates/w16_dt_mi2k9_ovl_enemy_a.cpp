// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A8@ (out of line, flags 0; bases UnkP
// vptr 0x1C / UnkQ vptr 0x48 as in w14_dt_mi2k9_base1oo_flagrel_meminl_memoo; CD_@A8@ is the w16 destructor
// w16_dt_mi2k9_call2_sp2_mem4_vobj2 in the main ELF). Body: `if (p720) { delete p720; p720 = 0; }` (CD_@A1@, out of
// line, deleting form called directly); intrusive release of p700 (u16 flag at +4, s16 count at +6; virtual
// delete at zero); shared-flag release (u8 flag +0x590; count D_@A2@; func_@A3@(D_@A4@) at zero; u8 D_@A5@
// cleared). Members: boost::shared_ptr +0x594; C_@A6@ : CD_@A7@ at +0x59C (vptr 0, inline destructor, base out of
// line); six C_@A9@ (16 bytes, vptr +0xC, inline empty virtual destructor) at +0x600, +0x620 .. +0x660.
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
extern s32 D_@A2@;
extern u8 D_@A4@[];
extern u8 D_@A5@;
extern "C" void func_@A3@(void* p);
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
    u8 pad1[3];
    W16SharedPtr sp;
    C_@A6@ m;
    u8 pad2[0x600 - 0x5A0];
    C_@A9@ v0;
    u8 pad3[0x10];
    C_@A9@ v1;
    C_@A9@ v2;
    C_@A9@ v3;
    C_@A9@ v4;
    C_@A9@ v5;
    u8 pad4[0x700 - 0x670];
    W16Ref_@SELF@* p700;
    u8 pad5[0x1C];
    CD_@A1@* p720;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (p720) {
        delete p720;
        p720 = 0;
    }
    if (p700) p700->release();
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
