// Family template: if (self) { self->px = r->px; self->pi = r->pi; if (self->pi) ++self->pi->use_count_; }  (shared_ptr copy into storage, first arg unused). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Cnt_@SELF@ { long use_count_; long weak_count_; };
struct W19Sp_@SELF@ { s32 px; W19Cnt_@SELF@* pi; };
extern "C" void func_@SELF@(void* unused, W19Sp_@SELF@* self, const W19Sp_@SELF@* r) {
    if (self) {
        self->px = r->px;
        self->pi = r->pi;
        if (self->pi != 0) ++self->pi->use_count_;
    }
}
