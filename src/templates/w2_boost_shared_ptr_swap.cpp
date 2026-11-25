// Family template: boost::shared_ptr<T>::swap(shared_ptr& other) (boost 1.34):
//   std::swap(px, other.px); pn.swap(other.pn);   with shared_count::swap(r): tmp = r.pi_; r.pi_ = pi_; pi_ = tmp;
// Layout {px at 0, pn.pi_ at 4}. No relocations; written as a free function with the address-based name.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_SHARED_PTR_SWAP
#define DEF_W2_SHARED_PTR_SWAP
struct UnkSpCountedBase;
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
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
};
#endif
extern "C" void func_@SELF@(UnkSharedPtr* self, UnkSharedPtr& other) {
    unk_swap(self->px, other.px);
    self->pn.swap(other.pn);
}
