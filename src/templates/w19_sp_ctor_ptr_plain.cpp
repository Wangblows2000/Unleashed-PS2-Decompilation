// Family template: out-of-line boost::shared_ptr<T>::shared_ptr(T* p) for a plain T (trivial destructor; failure path `delete p` =
// operator delete 0x000D6BF0): px(p), pn(p), then sp_enable_shared_from_this @A6@; returns this. impl vtables @A1@/@A2@,
// bad_alloc @A4@ : exception @A3@, throw_exception @A5@. Names unknown.
// SYMBOL: __ct__11CC_@SELF@FP6UnkObj
#include "common.h"
struct UnkObj {
    u32 unk0;
};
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
