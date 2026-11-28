// Family template: out-of-line destructor of CD_@SELF@ = {owning pointer at 0 to S = {word; boost::shared_ptr a at
// +4; boost::shared_ptr b at +0xC} (non-virtual, `delete p`, every destructor inline)}; deleting path calls
// operator delete. Same S as w16_dt_pair_str_owns_inl. Layout TENTATIVE.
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
struct W16S3_@SELF@ {
    u32 unk0;
    W16SharedPtr a;
    W16SharedPtr b;
};
struct CD_@SELF@ {
    W16S3_@SELF@* p;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    delete p;
}
