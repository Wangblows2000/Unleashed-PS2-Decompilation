// Family template: boost::shared_ptr<Base>(new T) returned by value (hidden pointer). T (sizeof @N0@) has an
// inline constructor: out-of-line base constructor CC_@A0@, then two inline derived levels storing vtables
// @A1@ and @A2@. Inline shared_count(p) -> new sp_counted_impl_p<T> (vtables @A4@ : @A3@), BOOST_NO_EXCEPTIONS
// path (virtual delete p; throw_exception @A7@ (bad_alloc @A6@ : exception @A5@)), then
// sp_enable_shared_from_this @A8@. All boost addresses are placeholders (overlay copies).
// SYMBOL: func_@SELF@
#include "common.h"
struct CC_@A0@ {
    CC_@A0@();
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~CC_@A0@();
};
struct C_@A1@ : CC_@A0@ {
    C_@A1@() {}
    virtual ~C_@A1@();
};
struct C_@A2@ : C_@A1@ {
    u8 unk[@N0@ - 4];
    C_@A2@() {}
    virtual ~C_@A2@();
};
struct C_@A3@ {
    long use_count_;
    long weak_count_;
    C_@A3@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A3@() {}
};
struct C_@A4@ : C_@A3@ {
    C_@A2@* px_;
    C_@A4@(C_@A2@* p) : px_(p) {}
    virtual ~C_@A4@();
};
struct C_@A5@ {
    virtual ~C_@A5@() {}
};
struct C_@A6@ : C_@A5@ {
};
extern "C" {
void func_@A7@(const C_@A5@& e);
void func_@A8@(void* pn, C_@A2@* p, C_@A2@* q);
}
struct UnkSharedCount {
    C_@A3@* pi_;
    UnkSharedCount(C_@A2@* p) : pi_(0) {
        pi_ = new C_@A4@(p);
        if (pi_ == 0) {
            delete p;
            func_@A7@(C_@A6@());
        }
    }
};
struct UnkSharedPtr {
    C_@A2@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A2@* p) : px(p), pn(p) { func_@A8@(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@() {
    return UnkSharedPtr(new C_@A2@());
}
