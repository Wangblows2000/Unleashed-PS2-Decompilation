// Family template: copies the boost::shared_ptr stored at +@N0@/+@N1@ of the second argument into the first
// (px, pi_; ++use_count_ if pi_), void return. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkSpCountedBase19 {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase19();
};
struct UnkSp19 {
    void* px;
    UnkSpCountedBase19* pi_;
};
extern "C" void func_@SELF@(UnkSp19* self, u8* o) {
    self->px = *(void**)(o + @N0@);
    self->pi_ = *(UnkSpCountedBase19**)(o + @N1@);
    if (self->pi_ != 0) ++self->pi_->use_count_;
}
