// Family template: non-virtual destructor of CD_@SELF@ whose only destructible member is a
// boost::shared_ptr-like pair (px at +0x0, shared_count pn at +0x4). The inline ~shared_count releases the
// counted base: long use_count_/weak_count_ at +0x0/+0x8, vptr at +0x10, dispose = slot 1, destroy = slot 2.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_W1_SP_COUNTED_BASE
#define DEF_W1_SP_COUNTED_BASE
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) {
            destroy();
        }
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    ~UnkSharedCount() {
        if (pi_ != 0) {
            pi_->release();
        }
    }
};
#endif
struct CD_@SELF@ {
    void* px;
    UnkSharedCount pn;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
