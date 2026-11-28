// Family template: non-virtual destructor of an MSL vector-like container of boost::shared_ptr<T> {unk0, size at 4,
// data at 8}: elements destroyed from the back, size = 0, data freed by func_000D6BF0 when non-null, then the deleting
// path (flag > 0 calls func_000D6BF0(this)). Interpretation TENTATIVE (names unknown).
// SYMBOL: __dt__11CD_@SELF@Fv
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
extern "C" void func_000D6BF0(void* p);
struct CD_@SELF@ {
    u32 unk0;
    u32 size;
    UnkSharedPtr* data;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    UnkSharedPtr* first = data;
    UnkSharedPtr* last = first + size;
    while (first < last) {
        --last;
        last->~UnkSharedPtr();
    }
    size = 0;
    if (data) func_000D6BF0(data);
}
