// Family template: boost::shared_ptr<Base>(new T) returned by value (hidden pointer), generated shape.
// T (sizeof @N0@): out-of-line base constructor CC_@A0@, then 2 inline derived levels each storing its vptr
// and then constructing its own 16-byte members (12 bytes plain data, vptr at +0xC, inline constructor calling
// func_001F94C0(this) after the vptr store). level 2: members at 0x60,0x70.
// Inline shared_count: new sp_counted_impl_p<T> (vtables @A5@ : @A4@), BOOST_NO_EXCEPTIONS path (virtual delete p;
// throw_exception 0x000D15C0 (bad_alloc @A7@ : exception @A6@)), then sp_enable_shared_from_this @A8@. TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_001F94C0(void* p);
struct W10SpMemData_@SELF@ {
    u32 unk0[3];
};
struct C_@A3@ : W10SpMemData_@SELF@ {
    C_@A3@() { func_001F94C0(this); }
    virtual ~C_@A3@();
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
    C_@A3@ m60;
    C_@A3@ m70;
#if @N0@ - 0x80 > 0
    u8 tail[@N0@ - 0x80];
#endif
    C_@A2@() {}
    virtual ~C_@A2@();
};
struct C_@A4@ {
    long use_count_;
    long weak_count_;
    C_@A4@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A4@() {}
};
struct C_@A5@ : C_@A4@ {
    C_@A2@* px_;
    C_@A5@(C_@A2@* p) : px_(p) {}
    virtual ~C_@A5@();
};
struct C_@A6@ {
    virtual ~C_@A6@() {}
};
struct C_@A7@ : C_@A6@ {
};
extern "C" {
void func_000D15C0(const C_@A6@& e);
void func_@A8@(void* pn, C_@A2@* p, C_@A2@* q);
}
struct UnkSharedCount {
    C_@A4@* pi_;
    UnkSharedCount(C_@A2@* p) : pi_(0) {
        pi_ = new C_@A5@(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_@A7@());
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
