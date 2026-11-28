// Family template (variant of w13_sp_new_heap_inline3_arg2: second argument by const reference, object size @N0@): returns
// boost::shared_ptr<T>(new T(a, b)) by value (hidden pointer); allocation bracketed by the heap-id push/pop
// (func_000D6480(2) / func_000D64A0()); T's constructor inlined over a three-level chain C_@A0@ : C_@A1@ : C_@A2@
// (vtables stored in order at +0xC, the base clears its first word), T stores a and b at +0x10/+0x14, size 0x18.
// shared_count(p) as in boost_shared_ptr_new (sp_counted_base 0x0084A720, impl @A3@, BOOST_NO_EXCEPTIONS path with
// delete p through virtual slot 0, bad_alloc 0x0084A6B0 : exception 0x0084A6A0), sp_enable_shared_from_this
// 0x000E9D30. Argument types unknown (32-bit words).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W13_SP_NEW_HEAP_COMMON
#define DEF_W13_SP_NEW_HEAP_COMMON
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
extern "C" {
void func_000D15C0(const C_0084A6A0& e);
void func_000D6480(s32 heap);
void func_000D64A0();
}
#endif
struct C_@A0@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A0@() { unk0 = 0; }
    virtual ~C_@A0@();
};
struct C_@A1@ : C_@A0@ {
    C_@A1@() {}
    virtual ~C_@A1@();
};
struct C_@A2@ : C_@A1@ {
    u32 unk10;
    u32 unk14;
    u8 padx[@N0@ - 0x18];
    C_@A2@(u32 a, u32 b) : unk10(a), unk14(b) {}
    virtual ~C_@A2@();
};
struct C_@A3@ : C_0084A720 {
    C_@A2@* px_;
    C_@A3@(C_@A2@* p) : px_(p) {}
    virtual ~C_@A3@();
};
extern "C" void func_000E9D30(void* pn, C_@A2@* p, C_@A2@* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_@A2@* p) : pi_(0) {
        pi_ = new C_@A3@(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_@A2@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A2@* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@(u32 a, const u32& b) {
    func_000D6480(2);
    C_@A2@* p = new C_@A2@(a, b);
    func_000D64A0();
    return UnkSharedPtr(p);
}
