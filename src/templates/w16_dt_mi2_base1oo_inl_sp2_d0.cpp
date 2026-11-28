// Family template (variant of w16_dt_mi2_base1oo_inl_sp2): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@ (vptr 0, out of line, flags 0;
// destructor + 12 virtuals, so the secondary sub-table starts at vtable + 0x3C), C_@A2@ at +0xD0 (vptr 0, inline
// empty virtual destructor; members boost::shared_ptr at +4 and +0xC). No body. Roles TENTATIVE.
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
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    u8 unk4[0xCC];
};
#endif
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
    virtual ~C_@A2@() {}
    W16SharedPtr a;
    W16SharedPtr b;
};
#endif
struct C_@A0@ : CD_@A1@, C_@A2@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
