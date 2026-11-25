// Family template: boost::shared_ptr<T>(new T) returned by value (hidden pointer) where the allocation is bracketed
// by the game's heap-id push/pop (func_000D6480(2) before, func_000D64A0() after; small-data byte stack) and T's
// constructor is inlined: a three-level class chain C_@A0@ : C_@A1@ : C_@A2@ (vtables stored in order at +0xC,
// the base clears its first word; T has three words before its vptr, size 0x10, virtual destructor first).
// shared_count(p) as in boost_shared_ptr_new (sp_counted_base vtable 0x0084A720, impl vtable @A3@, long counts = 1,
// px_ at 0x18; BOOST_NO_EXCEPTIONS: delete p; throw_exception(bad_alloc()) 0x000D15C0 with bad_alloc 0x0084A6B0 :
// exception 0x0084A6A0), then sp_enable_shared_from_this 0x000E9D30. The fixed main-executable addresses are the
// ones every boost_shared_ptr_new member uses. Whether the push/pop is a guard object or plain calls is unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_SP_NEW_HEAP_COMMON
#define DEF_W2_SP_NEW_HEAP_COMMON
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
    C_@A2@() {}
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
extern "C" UnkSharedPtr func_@SELF@() {
    func_000D6480(2);
    C_@A2@* p = new C_@A2@();
    func_000D64A0();
    return UnkSharedPtr(p);
}
