// Family template: boost::shared_ptr<T>(new T(a, b, c)) between heap push(2)/pop, T of size 0x40 (three-class chain,
// vptr +0xC): word +0x10 = a, u8 +0x14 = b, words +0x18..+0x20 = 0, word +0x24 = c, member +0x30 built from D_007C2DD0.
// @A4@ sp_counted_base, @A5@ exception, @A6@ bad_alloc, @A7@ throw_exception, @A8@ sp_enable_shared_from_this,
// @A9@ vtable of the embedded member class whose constructor calls func_001F9760(member, s). Field meanings UNKNOWN.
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
extern "C" void func_001F9760(C_@A9@* self, const char* s);
extern "C" const char D_007C2DD0[];
struct C_@A9@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A9@(const char* s) { func_001F9760(this, s); }
    virtual ~C_@A9@();
};
struct C_@A2@ : C_@A1@ {
    u32 unk10;
    u8 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    C_@A9@ unk30;
    C_@A2@(u32 a, u8 b, u32 c) : unk10(a), unk14(b), unk18(0), unk1C(0), unk20(0), unk24(c), unk30(D_007C2DD0) {}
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
extern "C" UnkSharedPtr func_@SELF@(const u32& a, const u8& b, const u32& c) {
    func_000D6480(2);
    C_@A2@* p = new C_@A2@(a, b, c);
    func_000D64A0();
    return UnkSharedPtr(p);
}
