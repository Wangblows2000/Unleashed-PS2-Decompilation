// Family template: boost::shared_ptr<T>::shared_ptr(shared_ptr const& r) : px(r.px), pn(r.pn) {} (boost 1.34),
// out of line; shared_count(shared_count const& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); } with the
// non-atomic add_ref_copy() { ++use_count_; } (long). MW constructors return this.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    void add_ref_copy() { ++use_count_; }
};
struct UnkSharedPtrCC {
    void* px;
    UnkSpCountedBase* pi_;
};
extern "C" UnkSharedPtrCC* func_@SELF@(UnkSharedPtrCC* self, const UnkSharedPtrCC& r) {
    self->px = r.px;
    self->pi_ = r.pi_;
    if (self->pi_ != 0) self->pi_->add_ref_copy();
    return self;
}
