// Family template: boost::shared_ptr<T>(new T) returned by value (hidden pointer), T (size 0x78, at least 0x68) = out-of-line base
// constructor CC_00163E30 (size 0x60), then inline constructors of three intermediate classes (vtables 0084B4B0, 0084BD20, 00854DF0) and the
// final class C_00857000; C_0084BD20 zeroes the 64-bit value at +0x60. Heap-allocated shared_count (impl vtable 0084D170; fixed base
// vtables 0x0084A720, 0x0084A6A0, 0x0084A6B0) and failure path (virtual delete p, throw_exception 0x000D15C0) as in
// boost_shared_ptr_new. Names and fields UNKNOWN.
// SYMBOL: func_001AD9C0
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
struct CC_00163E30 : UnkObjBase {
    u8 unk[0x60 - 4];
    CC_00163E30();
};
struct C_0084B4B0 : CC_00163E30 {
    C_0084B4B0() {}
    virtual ~C_0084B4B0();
};
struct C_0084BD20 : C_0084B4B0 {
    long unk60;
    C_0084BD20() : unk60(0) {}
    virtual ~C_0084BD20();
};
struct C_00854DF0 : C_0084BD20 {
    u8 unkp[0x74 - 0x68];
    int unk74;
    C_00854DF0() : unk74(0) {}
    virtual ~C_00854DF0();
};
struct C_00857000 : C_00854DF0 {
#if 0x78 - 0x78 > 0
    u8 unkt[0x78 - 0x78];
#endif
    C_00857000() {}
    virtual ~C_00857000();
};
struct C_0084D170 : C_0084A720 {
    C_00857000* px_;
    C_0084D170(C_00857000* p) : px_(p) {}
    virtual ~C_0084D170();
};
extern "C" void func_000E9D30(void* pn, C_00857000* p, C_00857000* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00857000* p) : pi_(0) {
        pi_ = new C_0084D170(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_00857000* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00857000* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_001AD9C0() {
    return UnkSharedPtr(new C_00857000());
}
