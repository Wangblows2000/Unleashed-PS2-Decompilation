// Family template (variant of w2_boost_shared_ptr_ctor_ptr for a T without virtual destructor): out-of-line boost::shared_ptr<T>::shared_ptr(T* p) : px(p), pn(p) { sp_enable_shared_from_this(
// pn, p, p); } (boost 1.34, BOOST_NO_EXCEPTIONS, -Cpp_exceptions off), returning this. Inline shared_count(p):
// pi_ = new sp_counted_impl_p<T>(p) (operator new(0x20); vtables @A1@ sp_counted_base : @A2@ impl, long counts = 1,
// px_ at 0x18); on allocation failure `delete p` (T has a non-virtual out-of-line destructor @A7@,
// called directly as the deleting destructor (p, 1) without a null check at the call) and
// throw_exception(bad_alloc()) @A5@ with bad_alloc @A4@ : exception @A3@ (temporary on the stack); then
// sp_enable_shared_from_this @A6@ (the variadic no-op). Same pieces as boost_shared_ptr_new.
// The shared_ptr class is named after the constructor's address (CC_<address>).
// SYMBOL: __ct__11CC_@SELF@FP11CD_@A7@
#include "common.h"
struct CD_@A7@ {
    u32 unk0;
    ~CD_@A7@();
};
typedef CD_@A7@ UnkObj;
struct C_@A1@ {
    long use_count_;
    long weak_count_;
    C_@A1@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A1@() {}
};
struct C_@A2@ : C_@A1@ {
    UnkObj* px_;
    C_@A2@(UnkObj* p) : px_(p) {}
    virtual ~C_@A2@();
};
struct C_@A3@ {
    virtual ~C_@A3@() {}
};
struct C_@A4@ : C_@A3@ {
};
extern "C" {
void func_@A5@(const C_@A3@& e);
void func_@A6@(void* pn, UnkObj* p, UnkObj* q);
}
struct UnkSharedCount {
    C_@A1@* pi_;
    UnkSharedCount(UnkObj* p) : pi_(0) {
        pi_ = new C_@A2@(p);
        if (pi_ == 0) {
            delete p;
            func_@A5@(C_@A4@());
        }
    }
};
struct CC_@SELF@ {
    UnkObj* px;
    UnkSharedCount pn;
    CC_@SELF@(UnkObj* p);
};
CC_@SELF@::CC_@SELF@(UnkObj* p) : px(p), pn(p) {
    func_@A6@(&pn, p, p);
}
