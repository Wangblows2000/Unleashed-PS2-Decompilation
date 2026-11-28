// Family template: boost::detail::sp_counted_impl_p<T>::sp_counted_impl_p(T* p) : px_(p) {} with the
// sp_counted_base constructor out of line (CC_@A1@, vptr at +0x10); returns this. Class C_@A0@ is named after its vtable.
// SYMBOL: __ct__10C_@A0@FP6UnkObj
#include "common.h"
struct UnkObj;
struct CC_@A1@ {
    long use_count_;
    long weak_count_;
    CC_@A1@();
    virtual ~CC_@A1@();
};
struct C_@A0@ : CC_@A1@ {
    UnkObj* px_;
    C_@A0@(UnkObj* p);
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@(UnkObj* p) : px_(p) {}
