// Family template: out-of-line destructor of CD_@SELF@ = {pointer p0 at 0 to a polymorphic class (vptr at +0xD4,
// virtual destructor in vtable slot 3); boost::shared_ptr at +4, +0xC, +0x14; pointer p1 at +0x1C to CD_@A0@
// (out-of-line destructor, deleting form called directly)}. Body: `if (p1) { delete p1; p1 = 0; } if (p0) { delete p0; p0 = 0; }`
// then the shared_ptr members in reverse order; deleting path calls operator delete. Roles TENTATIVE.
// SYMBOL: __dt__11CD_@SELF@Fv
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
struct CD_@A0@ {
    u32 unk0;
    ~CD_@A0@();
};
struct W16PolyD4_@SELF@ {
    u32 data[53];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~W16PolyD4_@SELF@();
};
struct CD_@SELF@ {
    W16PolyD4_@SELF@* p0;
    W16SharedPtr a;
    W16SharedPtr b;
    W16SharedPtr c;
    CD_@A0@* p1;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (p1) {
        delete p1;
        p1 = 0;
    }
    if (p0) {
        delete p0;
        p0 = 0;
    }
}
