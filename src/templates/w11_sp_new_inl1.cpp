// Family template: boost::shared_ptr<T>(new T) returned by value (hidden pointer), T (sizeof @N0@) constructed
// inline: out-of-line base constructor CC_@A0@, then one inline vtable store C_@A2@. Boost pieces
// are placeholders (main or overlay copies): @A1@ sp_counted_base, @A3@ sp_counted_impl_p<T>, @A4@ exception,
// @A5@ bad_alloc, @A6@ throw_exception, @A7@ sp_enable_shared_from_this. Delete through virtual slot 3.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@ {
    long use_count_;
    long weak_count_;
    C_@A1@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A1@() {}
};
struct C_@A4@ {
    virtual ~C_@A4@() {}
};
struct C_@A5@ : C_@A4@ {
};
extern "C" void func_@A6@(const C_@A4@& e);
struct CC_@A0@ {
    CC_@A0@();
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~CC_@A0@();
};
struct C_@A2@ : CC_@A0@ {
    u8 unk[@N0@ - 4];
    C_@A2@() {}
    virtual ~C_@A2@();
};
struct C_@A3@ : C_@A1@ {
    C_@A2@* px_;
    C_@A3@(C_@A2@* p) : px_(p) {}
    virtual ~C_@A3@();
};
extern "C" void func_@A7@(void* pn, C_@A2@* p, C_@A2@* q);
struct UnkSharedCount {
    C_@A1@* pi_;
    UnkSharedCount(C_@A2@* p) : pi_(0) {
        pi_ = new C_@A3@(p);
        if (pi_ == 0) {
            delete p;
            func_@A6@(C_@A5@());
        }
    }
};
struct UnkSharedPtr {
    C_@A2@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A2@* p) : px(p), pn(p) { func_@A7@(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@() {
    return UnkSharedPtr(new C_@A2@());
}
