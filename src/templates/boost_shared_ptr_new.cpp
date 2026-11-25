// Family template: boost::shared_ptr<Base>(new T) returned by value (hidden pointer): operator new(@N0@), out-of-line
// T constructor CC_@A0@ (returns this), inline shared_count(p) -> new sp_counted_impl_p<T> (vtables @A2@ : @A1@,
// long use/weak counts = 1, px at +0x18), BOOST_NO_EXCEPTIONS path (delete p; throw_exception(bad_alloc()) @A5@ with
// bad_alloc @A4@ : exception @A3@), then sp_enable_shared_from_this @A6@. Needs -Cpp_exceptions off (X19).
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkObjBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~UnkObjBase();
};
struct CC_@A0@ : UnkObjBase {
    u8 unk[@N0@ - 4];
    CC_@A0@();
};
struct C_@A1@ {
    long use_count_;
    long weak_count_;
    C_@A1@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A1@() {}
};
struct C_@A2@ : C_@A1@ {
    CC_@A0@* px_;
    C_@A2@(CC_@A0@* p) : px_(p) {}
    virtual ~C_@A2@();
};
struct C_@A3@ {
    virtual ~C_@A3@() {}
};
struct C_@A4@ : C_@A3@ {
};
extern "C" {
void func_@A5@(const C_@A3@& e);
void func_@A6@(void* pn, CC_@A0@* p, CC_@A0@* q);
}
struct UnkSharedCount {
    C_@A1@* pi_;
    UnkSharedCount(CC_@A0@* p) : pi_(0) {
        pi_ = new C_@A2@(p);
        if (pi_ == 0) {
            delete p;
            func_@A5@(C_@A4@());
        }
    }
};
struct UnkSharedPtr {
    UnkObjBase* px;
    UnkSharedCount pn;
    UnkSharedPtr(CC_@A0@* p) : px(p), pn(p) { func_@A6@(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@() {
    return UnkSharedPtr(new CC_@A0@());
}
