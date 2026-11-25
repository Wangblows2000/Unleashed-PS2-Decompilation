// Family template: copy-initialise a boost::shared_ptr from another without returning this:
//   px = r.px; pn.pi_ = r.pn.pi_; if (pi_ != 0) pi_->add_ref_copy();   (add_ref_copy: ++use_count_, a long)
// i.e. the body of boost 1.34 shared_ptr(shared_ptr const&) / shared_count(shared_count const&) in a function that
// returns nothing (MW constructors return this, so the enclosing function is not the constructor itself; placement
// new adds a null check and does not match). Written out as statements.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_SP_COPY_INIT
#define DEF_W2_SP_COPY_INIT
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    void add_ref_copy() { ++use_count_; }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
#endif
extern "C" void func_@SELF@(UnkSharedPtr* self, const UnkSharedPtr& r) {
    self->px = r.px;
    self->pn.pi_ = r.pn.pi_;
    if (self->pn.pi_ != 0) self->pn.pi_->add_ref_copy();
}
