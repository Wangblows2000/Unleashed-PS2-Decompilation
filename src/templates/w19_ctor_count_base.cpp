// Family template: boost sp_counted_base constructor C_@A0@() : use_count_(1), weak_count_(1) (out of line, vptr at
// +0x10); returns this. Names unknown.
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
struct C_@A0@ {
    long use_count_;
    long weak_count_;
    C_@A0@();
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@() : use_count_(1), weak_count_(1) {}
