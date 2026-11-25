// Family template: clear() of an MSL vector-like container of boost::shared_ptr<T> {unk0, size at 4, data at 8}:
// destroy the elements from the back (`while (first < last) (--last)->~shared_ptr();`, MW rotates the loop and
// checks this != 0 per implicit destructor level), then size = 0. Release chain as in w2_msl_alloc_destroy_sp.
// Interpretation TENTATIVE (layout read from the code; the MSL member names are unknown).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_VEC_SP_CLEAR
#define DEF_W2_VEC_SP_CLEAR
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
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
struct UnkSpVector {
    u32 unk0;
    u32 size;
    UnkSharedPtr* data;
};
#endif
extern "C" void func_@SELF@(UnkSpVector* self) {
    UnkSharedPtr* first = self->data;
    UnkSharedPtr* last = first + self->size;
    while (first < last) {
        --last;
        last->~UnkSharedPtr();
    }
    self->size = 0;
}
