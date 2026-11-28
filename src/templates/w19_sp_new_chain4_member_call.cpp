// Family template: variant of w19_sp_new_chain3_zero2 with one more empty derived class C_@A0@ over C_@A7@, whose constructor stores the vptr of an embedded member at +@N2@ and then calls its out-of-line init func_@A6@(this+@N1@). Names unknown.
// constructor CC_@A1@ (size 0x60), then inline constructors of two intermediate classes (vtables @A2@, @A3@) and the
// final class C_@A0@; C_@A3@ zeroes the 64-bit value at +0x60. Heap-allocated shared_count (impl vtable @A4@; fixed base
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
extern u8 D_@A5@[];
extern "C" void func_@A6@(u8* m);
struct C_@A7@ : C_@A3@ {
    u8 unkt[@N0@ - 0x68];
    C_@A7@() {
        *(volatile u32*)((u8*)this + @N2@) = (u32)D_@A5@;
        func_@A6@((u8*)this + @N1@);
    }
    virtual ~C_@A7@();
};
struct C_@A0@ : C_@A7@ {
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
