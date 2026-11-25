// Family template: boost::shared_ptr<T>(new T(...)) between heap push(2) / pop (0x000D6480 / 0x000D64A0), generated
// shape. T (sizeof @N0@) = three-level inline class chain (base: 3 words with unk0 = 0, vptr at +0xC; vtables
// @A0@, @A1@, @A2@) with fields from +0x10: ms ms rf rf rb rb rb z.
// Overlay copies of the boost vtables: @A3@ sp_counted_impl_p, @A4@ sp_counted_base, @A5@ exception, @A6@ bad_alloc;
// @A7@ throw_exception, @A8@ sp_enable_shared_from_this, @A9@ vtable of the embedded member class. Field meanings UNKNOWN.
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
struct C_@A9@;
extern "C" void func_001F94C0(C_@A9@* self);
extern "C" void func_001F9760(C_@A9@* self, const char* s);
struct C_@A9@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A9@() { func_001F94C0(this); }
    C_@A9@(const char* s) { func_001F9760(this, s); }
    virtual ~C_@A9@();
};
struct C_@A2@ : C_@A1@ {
    C_@A9@ unk10;
    C_@A9@ unk20;
    f32 unk30;
    f32 unk34;
    u8 unk38;
    u8 unk39;
    u8 unk3A;
    u32 unk3C;
#if @N0@ - 0x40 > 0
    u8 tail[@N0@ - 0x40];
#endif
    C_@A2@(const char* a0, const char* a1, f32 a2, f32 a3, u8 a4, u8 a5, u8 a6) : unk10(a0), unk20(a1), unk30(a2), unk34(a3), unk38(a4), unk39(a5), unk3A(a6), unk3C(0) {}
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
extern "C" UnkSharedPtr func_@SELF@(const char* a0, const char* a1, const f32& a2, const f32& a3, const u8& a4, const u8& a5, const u8& a6) {
    func_000D6480(2);
    C_@A2@* p = new C_@A2@(a0, a1, a2, a3, a4, a5, a6);
    func_000D64A0();
    return UnkSharedPtr(p);
}
