// Family template: allocator<boost::shared_ptr<T> >::destroy(pointer p) { p->~shared_ptr(); } (MSL allocator used
// by a container of shared_ptr). Inline chain ~shared_ptr -> ~shared_count -> sp_counted_base::release() (boost
// 1.34, non-atomic: long use_count_ at 0, weak_count_ at 8, vptr at 0x10: dispose = +0xC, destroy = +0x10); MW
// checks this != 0 for each implicit destructor level (p, then &p->pn). The allocator ($a0) is unused.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_ALLOC_DESTROY_SP
#define DEF_W2_ALLOC_DESTROY_SP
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
struct UnkAllocator {
    u8 unk0;
};
#endif
extern "C" void func_@SELF@(UnkAllocator* self, UnkSharedPtr* p) {
    p->~UnkSharedPtr();
}
