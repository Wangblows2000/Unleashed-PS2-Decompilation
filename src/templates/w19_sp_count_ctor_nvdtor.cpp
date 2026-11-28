// Family template: out-of-line boost::shared_count(T* p) constructor (T without virtual destructor): pi_ = new impl(p)
// (sp_counted_base vtable @A1@, impl @A2@); on allocation failure delete p through the out-of-line deleting destructor
// CD_@A0@ (p, 1) and throw_exception @A5@(bad_alloc @A4@ : exception @A3@). Class named after the constructor address. Names unknown.
// SYMBOL: __ct__11CC_@SELF@FP11CD_@A0@
#include "common.h"
struct CD_@A0@ {
    u32 unk0;
    ~CD_@A0@();
};
typedef CD_@A0@ UnkObj;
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
}
struct CC_@SELF@ {
    C_@A1@* pi_;
    CC_@SELF@(UnkObj* p);
};
CC_@SELF@::CC_@SELF@(UnkObj* p) : pi_(0) {
    pi_ = new C_@A2@(p);
    if (pi_ == 0) {
        delete p;
        func_@A5@(C_@A4@());
    }
}
