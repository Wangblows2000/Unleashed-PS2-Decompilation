// Family template: boost::shared_ptr<Base>(new T) returned by value (hidden pointer), generated shape.
// T (sizeof @N0@): out-of-line base constructor CC_@A0@, then 3 inline derived levels each storing its vptr
// and then constructing its own 16-byte members (12 bytes plain data, vptr at +0xC, inline constructor calling
// func_001F94C0(this) after the vptr store). level 2: members at 0x60,0x70; level 3: members at 0xA0,0xB0.
// Inline shared_count: new sp_counted_impl_p<T> (vtables @A6@ : @A5@), BOOST_NO_EXCEPTIONS path (virtual delete p;
// throw_exception 0x000D15C0 (bad_alloc @A8@ : exception @A7@)), then sp_enable_shared_from_this @A9@. TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_001F94C0(void* p);
struct W10SpMemData_@SELF@ {
    u32 unk0[3];
};
struct C_@A4@ : W10SpMemData_@SELF@ {
    C_@A4@() { func_001F94C0(this); }
    virtual ~C_@A4@();
};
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
struct C_@A2@ : C_@A1@ {
    u8 pad60[0x5C];
    C_@A4@ m60;
    C_@A4@ m70;
    C_@A2@() {}
    virtual ~C_@A2@();
};
struct C_@A3@ : C_@A2@ {
    u8 padA0[0x20];
    C_@A4@ mA0;
    C_@A4@ mB0;
#if @N0@ - 0xC0 > 0
    u8 tail[@N0@ - 0xC0];
#endif
    C_@A3@() {}
    virtual ~C_@A3@();
};
struct C_@A5@ {
    long use_count_;
    long weak_count_;
    C_@A5@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A5@() {}
};
struct C_@A6@ : C_@A5@ {
    C_@A3@* px_;
    C_@A6@(C_@A3@* p) : px_(p) {}
    virtual ~C_@A6@();
};
struct C_@A7@ {
    virtual ~C_@A7@() {}
};
struct C_@A8@ : C_@A7@ {
};
extern "C" {
void func_000D15C0(const C_@A7@& e);
void func_@A9@(void* pn, C_@A3@* p, C_@A3@* q);
}
struct UnkSharedCount {
    C_@A5@* pi_;
    UnkSharedCount(C_@A3@* p) : pi_(0) {
        pi_ = new C_@A6@(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_@A8@());
        }
    }
};
struct UnkSharedPtr {
    C_@A3@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A3@* p) : px(p), pn(p) { func_@A9@(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@() {
    return UnkSharedPtr(new C_@A3@());
}
