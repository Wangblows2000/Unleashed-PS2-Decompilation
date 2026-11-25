// Family template: allocator<pair<const K, V2> >::destroy(pointer p) { p->~value_type(); }
// as used by a map node (see the tree erase at 0x000FC2A0, which calls it with node + 0xC). K is one word; V2 at +4
// is a class whose first member is a boost::shared_ptr {px, pn.pi_} (one more implicit destructor level and this
// != 0 check than w2_msl_alloc_destroy_pair_sp; the real class is unknown). The inline chain ~pair -> ~shared_ptr -> ~shared_count ->
// sp_counted_base::release() (boost 1.34, non-atomic: long use_count_ at 0, weak_count_ at 8, vptr at 0x10:
// dispose = vtable +0xC, destroy = +0x10) gives MW's this != 0 checks on every implicit destructor.
// The allocator object is unused ($a0). Interpretation STRONG HYPOTHESIS (layout from the code).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_ALLOC_DESTROY_PAIR_WRAPSP
#define DEF_W2_ALLOC_DESTROY_PAIR_WRAPSP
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
struct UnkHoldsSharedPtr {
    UnkSharedPtr unk0;
};
struct UnkPairWordSp {
    u32 first;
    UnkHoldsSharedPtr second;
};
struct UnkAllocator {
    void destroy(UnkPairWordSp* p) { p->~UnkPairWordSp(); }
};
#endif
extern "C" void func_@SELF@(UnkAllocator* self, UnkPairWordSp* p) {
    p->~UnkPairWordSp();
}
