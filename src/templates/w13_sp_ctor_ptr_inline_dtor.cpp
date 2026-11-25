// Family template (variant of w2_boost_shared_ptr_ctor_ptr_nvdtor): out-of-line boost::shared_ptr<T>::shared_ptr(T* p)
// : px(p), pn(p) { sp_enable_shared_from_this(pn, p, p); } returning this, where T (vtable @A8@, vptr at +8, no
// virtual destructor) has an inline destructor over a base with an out-of-line non-virtual destructor @A7@, so the
// BOOST_NO_EXCEPTIONS `delete p` path is: null check, store T's vptr, base destructor (p, 0), operator delete.
// Shared pieces as in boost_shared_ptr_new: operator new(0x20), sp_counted_base @A1@ : sp_counted_impl_p @A2@
// (long counts = 1, px_ at 0x18), throw_exception(bad_alloc()) @A5@ with bad_alloc @A4@ : exception @A3@,
// sp_enable_shared_from_this @A6@. Real class names unknown.
// SYMBOL: __ct__11CC_@SELF@FP10C_@A8@
#include "common.h"
struct CD_@A7@ {
    u32 unk0;
    u32 unk4;
    virtual void unk_v0();
    ~CD_@A7@();
};
struct C_@A8@ : CD_@A7@ {
    ~C_@A8@() {}
};
typedef C_@A8@ UnkObj;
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
