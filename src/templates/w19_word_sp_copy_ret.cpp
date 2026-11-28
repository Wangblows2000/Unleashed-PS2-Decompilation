// Family template: self[0] = a; self[1] = c->px; self[2] = c->pi_; if (pi_) ++use_count_ (long); returns self.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Cnt_@SELF@ { long use_count_; };
struct W19Sp_@SELF@ { void* px; W19Cnt_@SELF@* pi_; };
struct W19Obj_@SELF@ { s32 a; W19Sp_@SELF@ sp; };
extern "C" W19Obj_@SELF@* func_@SELF@(W19Obj_@SELF@* self, s32 a, W19Sp_@SELF@* c) {
    void* px = c->px;
    W19Cnt_@SELF@* pi = c->pi_;
    self->a = a;
    self->sp.px = px;
    self->sp.pi_ = pi;
    if (pi != 0) ++pi->use_count_;
    return self;
}
