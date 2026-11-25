// Family template: as w10_sp_new_inline2_ovl, but T (sizeof @N0@) also has an embedded member at +0x70 (16
// bytes: 12 bytes of plain data, vptr @A9@ at +0xC) whose inline constructor calls func_@A7@(this) after
// storing its vptr. Base constructor CC_@A0@, two inline derived levels with vtables @A1@ and @A2@. Inline shared_count(p) -> new sp_counted_impl_p<T> (vtables @A4@ : @A3@), BOOST_NO_EXCEPTIONS
// path (virtual delete p; throw_exception 0x000D15C0 (bad_alloc @A6@ : exception @A5@)), then
// sp_enable_shared_from_this @A8@. All boost addresses are placeholders (overlay copies).
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A9@;
extern "C" void func_@A7@(C_@A9@* p);
struct CC_@A0@ {
    CC_@A0@();
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~CC_@A0@();
};
struct C_@A1@ : CC_@A0@ {
    C_@A1@() {}
    virtual ~C_@A1@();
};
struct W10SpMemData_@SELF@ {
    u32 unk0[3];
};
struct C_@A9@ : W10SpMemData_@SELF@ {
    C_@A9@() { func_@A7@(this); }
    virtual ~C_@A9@();
};
struct C_@A2@ : C_@A1@ {
    u8 unk[0x70 - 4];
    C_@A9@ m;
#if @N0@ - 0x80 > 0
    u8 tail[@N0@ - 0x80];
#endif
    C_@A2@() {}
    virtual ~C_@A2@();
};
struct C_@A3@ {
    long use_count_;
    long weak_count_;
    C_@A3@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A3@() {}
};
struct C_@A4@ : C_@A3@ {
    C_@A2@* px_;
    C_@A4@(C_@A2@* p) : px_(p) {}
    virtual ~C_@A4@();
};
struct C_@A5@ {
    virtual ~C_@A5@() {}
};
struct C_@A6@ : C_@A5@ {
};
extern "C" {
void func_000D15C0(const C_@A5@& e);
void func_@A8@(void* pn, C_@A2@* p, C_@A2@* q);
}
struct UnkSharedCount {
    C_@A3@* pi_;
    UnkSharedCount(C_@A2@* p) : pi_(0) {
        pi_ = new C_@A4@(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_@A6@());
        }
    }
};
struct UnkSharedPtr {
    C_@A2@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A2@* p) : px(p), pn(p) { func_@A8@(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@() {
    return UnkSharedPtr(new C_@A2@());
}
