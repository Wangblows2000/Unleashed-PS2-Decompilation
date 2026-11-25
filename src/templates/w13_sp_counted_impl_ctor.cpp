// Family template: out-of-line constructor of boost::detail::sp_counted_impl_p<T>(T* p) (STRONG HYPOTHESIS):
// sp_counted_base (vtable 0x0084A720, long use/weak counts = 1) then the impl vtable C_@A0@ and px_ = p at
// +0x18; returns this. T unknown.
// SYMBOL: __ct__10C_@A0@FPv
#include "common.h"
#ifndef DEF_W13_SP_COUNTED_BASE
#define DEF_W13_SP_COUNTED_BASE
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720();
};
#endif
struct C_@A0@ : C_0084A720 {
    void* px_;
    C_@A0@(void* p);
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@(void* p) : px_(p) {}
