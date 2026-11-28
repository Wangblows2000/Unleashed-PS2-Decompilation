// Family template: virtual destructor of C_@A0@ (vtable @A0@, vptr at 0, no base) with members boost::shared_ptr a
// (+4), boost::shared_ptr b (+0xC), a polymorphic 16-byte C_@A1@ (vptr at +0xC, inline empty virtual destructor)
// at +0x60 and a member wrapping an array of eight 16-byte CD_@A2@ (out-of-line destructor) at +0x90 (`this` check), destroyed through the MW
// runtime __destroy_arr; trivially destructible words between. Deleting path calls operator delete. Layout read
// from the code; roles TENTATIVE.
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
#ifndef DEF_W16_C_@A1@
#define DEF_W16_C_@A1@
struct C_@A1@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A1@() {}
};
#endif
struct CD_@A2@ {
    u32 unk[4];
    ~CD_@A2@();
};
struct W16Arr8_@A2@ {
    CD_@A2@ e[8];
};
struct C_@A0@ {
    virtual ~C_@A0@();
    W16SharedPtr a;
    W16SharedPtr b;
    u32 pad14[19];
    C_@A1@ v;
    u32 pad70[8];
    W16Arr8_@A2@ arr;
};
C_@A0@::~C_@A0@() {}
