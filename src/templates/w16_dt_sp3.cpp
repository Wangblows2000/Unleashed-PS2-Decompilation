// Family template: out-of-line non-virtual destructor of CD_@SELF@ = {3 boost::shared_ptr member(s) at 0, 8, ...}
// (inline shared_count release, 64-bit counts, vptr of sp_counted_base at +0x10); members destroyed in reverse
// order; deleting path calls operator delete. Layout read from the code.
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
struct CD_@SELF@ {
    W16SharedPtr sp0;
    W16SharedPtr sp1;
    W16SharedPtr sp2;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
