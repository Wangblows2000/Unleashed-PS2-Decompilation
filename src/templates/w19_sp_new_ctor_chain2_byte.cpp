// Family template: boost::shared_ptr<T>(new T) by value, T (size @N1@) = out-of-line base ctor CC_@A1@() (size @N0@), then two inline ctors (vtables @A3@, @A0@; the first clears a byte at +@N0@), total size @N1@. Variant of w19_sp_new_ctor_arg_call. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_0084A6B0 : C_0084A6A0 {
};
extern "C" void func_000D15C0(const C_0084A6A0& e);
struct UnkObjBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~UnkObjBase();
};
struct CC_@A1@ : UnkObjBase {
    u8 unk[@N0@ - 4];
    CC_@A1@();
};
struct C_@A3@ : CC_@A1@ {
    u8 unk70;
    u8 padz[@N1@ - @N0@ - 1];
    C_@A3@() { unk70 = 0; }
    virtual ~C_@A3@();
};
struct C_@A0@ : C_@A3@ {
    C_@A0@() { }
    virtual ~C_@A0@();
};
struct C_@A2@ : C_0084A720 {
    C_@A0@* px_;
    C_@A2@(C_@A0@* p) : px_(p) {}
    virtual ~C_@A2@();
};
extern "C" void func_000E9D30(void* pn, C_@A0@* p, C_@A0@* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_@A0@* p) : pi_(0) {
        pi_ = new C_@A2@(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_@A0@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A0@* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@() {
    return UnkSharedPtr(new C_@A0@());
}
