// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0xC after three words; no base).
// Body: `if (p4) { delete p4; p4 = 0; }` (p4 -> a heap holder of one boost::shared_ptr, inline destructors) and
// `if (p0) { p0->release(); p0 = 0; }` (intrusive count: u16 active at +4, s16 count at +6, virtual delete at
// zero). Deleting path calls operator delete. Roles TENTATIVE.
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
struct W16Ref2_@SELF@ {
    virtual ~W16Ref2_@SELF@();
    u16 active;
    s16 count;
    void release() {
        if (active) {
            if (--count == 0) delete this;
        }
    }
};
struct C_@A0@ {
    W16Ref2_@SELF@* p0;
    W16HoldSp* p4;
    u32 unk8;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (p4) {
        delete p4;
        p4 = 0;
    }
    if (p0) {
        p0->release();
        p0 = 0;
    }
}
