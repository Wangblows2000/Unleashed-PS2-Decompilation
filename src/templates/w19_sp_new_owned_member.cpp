// Family template: boost::shared_ptr<T>(new T) returned by value (hidden pointer), T (size @N0@) = out-of-line base
// constructor CC_@A1@ (class of size 0x5C), own vtable C_@A0@, then an owned member at +0x5C replaced with
// `new CC_@A3@` (size @N1@; local owner swapped in, old value deleted through virtual slot 3). Heap-allocated shared_count
// (impl vtable @A4@; fixed bases vtables 0x0084A720, 0x0084A6A0, 0x0084A6B0) and failure path (virtual delete p, throw_exception 0x000D15C0) as in boost_shared_ptr_new.
// Names and fields UNKNOWN.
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
struct CC_@A3@ : UnkObjBase {
    u8 unk[@N1@ - 4];
    CC_@A3@();
};
struct CC_@A1@ : UnkObjBase {
    u8 unk[0x5C - 4];
    CC_@A1@();
};
struct UnkOwner {
    UnkObjBase* p;
    UnkOwner() {}
    UnkOwner(UnkObjBase* q) : p(q) {}
    ~UnkOwner() { delete p; }
    void swap(UnkOwner& o) { UnkObjBase* t = p; p = o.p; o.p = t; }
    void reset(UnkObjBase* q) { UnkOwner(q).swap(*this); }
};
struct C_@A0@ : CC_@A1@ {
    UnkOwner unkm;
    u8 unkt[@N0@ - 0x5C - 4];
    C_@A0@() { UnkOwner t(new CC_@A3@()); t.swap(unkm); }
    virtual ~C_@A0@();
};
struct C_@A4@ : C_0084A720 {
    C_@A0@* px_;
    C_@A4@(C_@A0@* p) : px_(p) {}
    virtual ~C_@A4@();
};
extern "C" void func_000E9D30(void* pn, C_@A0@* p, C_@A0@* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_@A0@* p) : pi_(0) {
        pi_ = new C_@A4@(p);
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
