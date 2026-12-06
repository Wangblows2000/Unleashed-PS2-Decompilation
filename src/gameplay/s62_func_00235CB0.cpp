#include "common.h"
struct UnkObj { u32 unk0; u32 unk1; };
extern "C" void func_00235FD0(void* p, int f);
extern "C" void func_000D6BF0(void* p);
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct boost_detail_sp_counted_impl_p_SplinePath_Spline : boost_detail_sp_counted_base {
    UnkObj* px_;
    boost_detail_sp_counted_impl_p_SplinePath_Spline(UnkObj* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_SplinePath_Spline();
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_000D15C0(const std_exception& e);
struct CC_00235CB0 {
    boost_detail_sp_counted_base* pi_;
    CC_00235CB0(UnkObj* p);
};
CC_00235CB0::CC_00235CB0(UnkObj* p) : pi_(0) {
    pi_ = new boost_detail_sp_counted_impl_p_SplinePath_Spline(p);
    if (pi_ == 0) {
        if (p) { char* q = (char*)p + 4; if (q) { if (q) func_00235FD0(q, 0); } func_000D6BF0(p); }
        func_000D15C0(std_bad_alloc());
    }
}
