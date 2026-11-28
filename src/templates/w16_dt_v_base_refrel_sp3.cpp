// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr 0) : CD_@A1@ (out of line, flags 0).
// Body: `if (pC8) pC8->release();` (intrusive count: u16 active at +4, s16 count at +6, virtual delete at zero).
// Members: boost::shared_ptr at +0xB0, +0xB8, +0xC0. Deleting path calls operator delete. Roles TENTATIVE.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
void operator delete(void* p);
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
struct W16Ref3_@SELF@ {
    virtual ~W16Ref3_@SELF@();
    u16 active;
    s16 count;
    void release() {
        if (active) {
            if (--count == 0) delete this;
        }
    }
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
    u8 unk4[0xAC];
};
#endif
struct C_@A0@ : CD_@A1@ {
    W16SharedPtr sp0;
    W16SharedPtr sp1;
    W16SharedPtr sp2;
    W16Ref3_@SELF@* pC8;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (pC8) pC8->release();
}
