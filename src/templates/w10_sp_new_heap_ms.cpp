// Family template: boost::shared_ptr<T>(new T(...)) between heap push(2) / pop (0x000D6480 / 0x000D64A0), generated
// shape. T (sizeof @N0@) = three-level inline class chain (base: 3 words with unk0 = 0, vptr at +0xC; vtables
// @A0@, @A1@, @A2@) with fields from +0x10: ms.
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
#if @N0@ - 0x20 > 0
    u8 tail[@N0@ - 0x20];
#endif
    C_@A2@(const char* a0) : unk10(a0) {}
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
extern "C" UnkSharedPtr func_@SELF@(const char* a0) {
    func_000D6480(2);
    C_@A2@* p = new C_@A2@(a0);
    func_000D64A0();
    return UnkSharedPtr(p);
}
