// Family template: out-of-line boost::shared_ptr<T>::shared_ptr(T* p) : px(p), pn(p) { sp_enable_shared_from_this(
// pn, p, p); } returning this (boost 1.34, BOOST_NO_EXCEPTIONS, -Cpp_exceptions off) where nothing of shared_count
// is inlined: pi_ = new sp_counted_impl_p<T>(p) (operator new(0x20), out-of-line constructor CC_@A0@); on failure
// boost::checked_delete(p) (func_@A1@, out of line) and throw_exception(bad_alloc()) (0x000D15C0) with bad_alloc's
// out-of-line constructor 0x000E9E40 and destructor 0x000E9DE0 on a stack temporary; sp_enable_shared_from_this
// 0x000E9D30. The shared_ptr class is named after the constructor's address (CC_<address>); T is unknown.
// SYMBOL: __ct__11CC_@SELF@FP7W13UnkT
#include "common.h"
#ifndef DEF_W13_SP_CTOR_PTR_OOL
#define DEF_W13_SP_CTOR_PTR_OOL
struct W13UnkT;
struct CO_000E9E40_000E9DE0 {
    void* vt;
    CO_000E9E40_000E9DE0();
    ~CO_000E9E40_000E9DE0();
};
extern "C" {
void func_000D15C0(const CO_000E9E40_000E9DE0& e);
void func_000E9D30(void* pn, W13UnkT* p, W13UnkT* q);
}
#endif
struct CC_@A0@ {
    u8 unk[0x20];
    CC_@A0@(W13UnkT* p);
};
extern "C" void func_@A1@(W13UnkT* p);
struct W13SharedCount_@SELF@ {
    CC_@A0@* pi_;
    W13SharedCount_@SELF@(W13UnkT* p) : pi_(0) {
        pi_ = new CC_@A0@(p);
        if (pi_ == 0) {
            func_@A1@(p);
            func_000D15C0(CO_000E9E40_000E9DE0());
        }
    }
};
struct CC_@SELF@ {
    W13UnkT* px;
    W13SharedCount_@SELF@ pn;
    CC_@SELF@(W13UnkT* p);
};
CC_@SELF@::CC_@SELF@(W13UnkT* p) : px(p), pn(p) {
    func_000E9D30(&pn, p, p);
}
