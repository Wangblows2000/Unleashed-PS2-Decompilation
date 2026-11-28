// Family template: boost::detail::shared_count(shared_count const& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
// out of line, returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Cnt_@SELF@ { long use_count_; long weak_count_; };
struct W19Sc_@SELF@ { W19Cnt_@SELF@* pi_; };
extern "C" W19Sc_@SELF@* func_@SELF@(W19Sc_@SELF@* self, const W19Sc_@SELF@* r) {
    self->pi_ = r->pi_;
    if (self->pi_ != 0) ++self->pi_->use_count_;
    return self;
}
