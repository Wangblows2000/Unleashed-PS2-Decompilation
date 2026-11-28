// Family template: boost::shared_ptr<T>(new T) returned by value (hidden pointer), T (size @N1@, at least 0x68) = out-of-line base
// constructor CC_@A1@ (size 0x60), then inline constructors of three intermediate classes (vtables @A2@, @A3@, @A5@) and the
// final class C_@A0@ (the third intermediate class zeroes the word at +@N0@; object size @N1@); C_@A3@ zeroes the 64-bit value at +0x60. Heap-allocated shared_count (impl vtable @A4@; fixed base
// vtables 0x0084A720, 0x0084A6A0, 0x0084A6B0) and failure path (virtual delete p, throw_exception 0x000D15C0) as in
// boost_shared_ptr_new. Names and fields UNKNOWN.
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
    u8 unk[0x60 - 4];
    CC_@A1@();
};
struct C_@A2@ : CC_@A1@ {
    C_@A2@() {}
    virtual ~C_@A2@();
};
struct C_@A3@ : C_@A2@ {
    long unk60;
    C_@A3@() : unk60(0) {}
    virtual ~C_@A3@();
};
struct C_@A5@ : C_@A3@ {
    u8 unkt[@N0@ - 0x68];
    s32 unklast;
#if @N1@ - @N0@ - 4 > 0
    u8 unktail[@N1@ - @N0@ - 4];
#endif
    C_@A5@() : unklast(0) {}
    virtual ~C_@A5@();
};
struct C_@A0@ : C_@A5@ {
    C_@A0@() {}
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
