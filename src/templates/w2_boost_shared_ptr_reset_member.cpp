// Family template: `m.reset();` on a boost::shared_ptr member {px at @N0@, pn.pi_ at @N1@ (= @N0@ + 4)} of `this`,
// boost 1.34: reset() { this_type().swap(*this); } -- a null temporary swapped with the member (both words go
// through a stack temporary), then the temporary's ~shared_count -> sp_counted_base::release() (non-atomic,
// long counts, vptr at 0x10: dispose = +0xC, destroy = +0x10). px and pn are addressed separately so that both
// offsets can be placeholders; the enclosing member function and class are unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_SP_RESET_MEMBER
#define DEF_W2_SP_RESET_MEMBER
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
    UnkSharedCount() : pi_(0) {}
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    void swap(UnkSpCountedBase*& r) {
        UnkSpCountedBase* tmp = r;
        r = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    void swap(void*& opx, UnkSpCountedBase*& opn) {
        unk_swap(px, opx);
        pn.swap(opn);
    }
};
#endif
extern "C" void func_@SELF@(u8* self) {
    UnkSharedPtr().swap(*(void**)(self + @N0@), *(UnkSpCountedBase**)(self + @N1@));
}
