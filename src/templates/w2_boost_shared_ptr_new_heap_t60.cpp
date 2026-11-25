// Family template: boost::shared_ptr<T>(new T(a, b, c)) returned by value (hidden pointer), allocation bracketed by
// the heap-id push/pop (func_000D6480(2) / func_000D64A0()), T's constructor inlined: T = C_@A2@ : C_@A1@ : C_@A0@
// (same base chain and base layout as w2_boost_shared_ptr_new_heap_inline3), size 0x60: unk10 = a, unk14 = 1,
// three 0x10-byte sub-objects C_@A4@ at 0x20/0x30/0x40 (vptr at 0xC, constructed from b, c, b through the
// out-of-line three-float copy @A5@, which does not return this, so it is not a constructor), then a member at
// 0x50 whose inline constructor zeroes 3 words through a local pointer in a counted loop (indexing the member
// array directly, or a pointer-walking element-array construction, gives different code); T's constructor takes a by value (the caller's load of a comes first). shared_count part as in boost_shared_ptr_new (fixed main-executable
// addresses; impl vtable @A3@). Member names and argument types are unknown (TENTATIVE).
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
extern "C" void func_@A5@(void* self, const void* v);
struct C_@A4@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A4@(const void* v) { func_@A5@(this, v); }
    virtual ~C_@A4@();
};
struct UnkZero3 {
    u32 v[3];
    UnkZero3() {
        u32* p = v;
        for (u32 i = 0; i < 3; i++) p[i] = 0;
    }
};
struct C_@A2@ : C_@A1@ {
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    C_@A4@ unk20;
    C_@A4@ unk30;
    C_@A4@ unk40;
    UnkZero3 unk50;
    u32 unk5C;
    C_@A2@(u32 a, const void* b, const void* c) : unk10(a), unk14(1), unk20(b), unk30(c), unk40(b) {
    }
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
extern "C" UnkSharedPtr func_@SELF@(const u32& a, const void* b, const void* c) {
    func_000D6480(2);
    C_@A2@* p = new C_@A2@(a, b, c);
    func_000D64A0();
    return UnkSharedPtr(p);
}
