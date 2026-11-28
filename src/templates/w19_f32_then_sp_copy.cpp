// Family template: self->f = x; self->sp = *b (px, pi_; ++use_count_ if pi_); returns self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Cnt_@SELF@ { long use_count_; long weak_count_; };
struct W19Obj_@SELF@ { f32 f; void* px; W19Cnt_@SELF@* pi_; };
struct W19Sp_@SELF@ { void* px; W19Cnt_@SELF@* pi_; };
extern "C" W19Obj_@SELF@* func_@SELF@(W19Obj_@SELF@* self, W19Sp_@SELF@* b, f32 x) {
    void* px = b->px;
    self->f = x;
    W19Cnt_@SELF@* pi = b->pi_;
    self->px = px;
    self->pi_ = pi;
    if (self->pi_ != 0) ++self->pi_->use_count_;
    return self;
}
