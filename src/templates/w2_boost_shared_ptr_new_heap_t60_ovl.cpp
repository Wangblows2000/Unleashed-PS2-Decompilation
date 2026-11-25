// Family template: as w2_boost_shared_ptr_new_heap_t60, for overlay members that use their own module's copies of
// the boost/runtime pieces: @A6@ sp_counted_base vtable, @A7@ exception, @A8@ bad_alloc, @A9@ throw_exception.
// Placeholders @A0@..@A4@ as in that template; @A5@ is the module's sp_enable_shared_from_this; the three-float
// copy is the main executable's 0x001F9760 in every member.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A6@ {
    long use_count_;
    long weak_count_;
    C_@A6@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A6@() {}
};
struct C_@A7@ {
    virtual ~C_@A7@() {}
};
struct C_@A8@ : C_@A7@ {
};
extern "C" {
void func_@A9@(const C_@A7@& e);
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
extern "C" void func_001F9760(void* self, const void* v);
struct C_@A4@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A4@(const void* v) { func_001F9760(this, v); }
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
struct C_@A3@ : C_@A6@ {
    C_@A2@* px_;
    C_@A3@(C_@A2@* p) : px_(p) {}
    virtual ~C_@A3@();
};
extern "C" void func_@A5@(void* pn, C_@A2@* p, C_@A2@* q);
struct UnkSharedCount {
    C_@A6@* pi_;
    UnkSharedCount(C_@A2@* p) : pi_(0) {
        pi_ = new C_@A3@(p);
        if (pi_ == 0) {
            delete p;
            func_@A9@(C_@A8@());
        }
    }
};
struct UnkSharedPtr {
    C_@A2@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A2@* p) : px(p), pn(p) { func_@A5@(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@(const u32& a, const void* b, const void* c) {
    func_000D6480(2);
    C_@A2@* p = new C_@A2@(a, b, c);
    func_000D64A0();
    return UnkSharedPtr(p);
}
