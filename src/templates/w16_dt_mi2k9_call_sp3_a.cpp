// Family template (layout of w16_dt_mi2k9_flagrel_sp3_a: shared_ptr at 0x114, 0x120, 0x128): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A8@ (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48); base layout as in
// w14_dt_mi2k9_base1oo_flagrel_meminl_memoo). User body: one call
// of the out-of-line member func_@A4@(this) (cleanup).
// Members: three boost::shared_ptr at +0x114, +0x120, +0x128 (inline release). Class names are placeholders.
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
struct C_@A0@ : CD_@A8@ {
    u8 pad0[0x110 - 0x4C];
    u8 flag_unused;
#if 0x114 - 0x110 - 1 > 0
    u8 pad1[0x114 - 0x110 - 1];
#endif
    W16SharedPtr a;
#if 0x120 - 0x114 - 8 > 0
    u8 pad2[0x120 - 0x114 - 8];
#endif
    W16SharedPtr b;
#if 0x128 - 0x120 - 8 > 0
    u8 pad3[0x128 - 0x120 - 8];
#endif
    W16SharedPtr c;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A4@(this);
}
