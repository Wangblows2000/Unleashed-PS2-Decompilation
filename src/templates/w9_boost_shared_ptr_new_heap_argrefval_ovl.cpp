// Family template: as w2_boost_shared_ptr_new_heap_inline3_ovl, but the most-derived class constructor takes one word by value, passed from a reference parameter,
// word argument stored at +0x10 (object size 0x14): boost::shared_ptr<T>(new T(arg)) between heap push(2)/pop.
// @A4@ sp_counted_base, @A5@ exception, @A6@ bad_alloc, @A7@ throw_exception, @A8@ sp_enable_shared_from_this
// (all placeholders, so main-executable and overlay copies both fit). Argument type UNKNOWN (stored as a word).
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A4@ {
    long use_count_;
    long weak_count_;
    C_@A4@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A4@() {}
};
struct C_@A5@ {
    virtual ~C_@A5@() {}
};
struct C_@A6@ : C_@A5@ {
};
extern "C" {
void func_@A7@(const C_@A5@& e);
void func_000D6480(s32 heap);
void func_000D64A0();
}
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
    C_@A2@(u32 a) : unk10(a) {}
    virtual ~C_@A2@();
};
struct C_@A3@ : C_@A4@ {
    C_@A2@* px_;
    C_@A3@(C_@A2@* p) : px_(p) {}
    virtual ~C_@A3@();
};
extern "C" void func_@A8@(void* pn, C_@A2@* p, C_@A2@* q);
struct UnkSharedCount {
    C_@A4@* pi_;
    UnkSharedCount(C_@A2@* p) : pi_(0) {
        pi_ = new C_@A3@(p);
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
extern "C" UnkSharedPtr func_@SELF@(const u32& a) {
    func_000D6480(2);
    C_@A2@* p = new C_@A2@(a);
    func_000D64A0();
    return UnkSharedPtr(p);
}
