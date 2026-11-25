// Family template: boost::shared_ptr<Base>(new T) returned by value (hidden pointer), generated shape.
// T (sizeof @N0@): out-of-line base constructor CC_@A0@, then 4 inline derived levels each storing its vptr
// and then constructing its own 16-byte members (12 bytes plain data, vptr at +0xC, inline constructor calling
// func_001F94C0(this) after the vptr store). level 3: members at 0x60.
// Inline shared_count: new sp_counted_impl_p<T> (vtables @A7@ : @A6@), BOOST_NO_EXCEPTIONS path (virtual delete p;
// throw_exception 0x000D15C0 (bad_alloc 00862320 : exception 00862330)), then sp_enable_shared_from_this @A8@. TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_001F94C0(void* p);
struct W10SpMemData_@SELF@ {
    u32 unk0[3];
};
struct C_@A5@ : W10SpMemData_@SELF@ {
    C_@A5@() { func_001F94C0(this); }
    virtual ~C_@A5@();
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

    C_@A2@() {}
    virtual ~C_@A2@();
};
struct C_@A3@ : C_@A2@ {
    u8 pad60[0x5C];
    C_@A5@ m60;
    C_@A3@() {}
    virtual ~C_@A3@();
};
struct C_@A4@ : C_@A3@ {
#if @N0@ - 0x70 > 0
    u8 tail[@N0@ - 0x70];
#endif
    C_@A4@() {}
    virtual ~C_@A4@();
};
struct C_@A6@ {
    long use_count_;
    long weak_count_;
    C_@A6@() : use_count_(1), weak_count_(1) {}
    virtual ~C_@A6@() {}
};
struct C_@A7@ : C_@A6@ {
    C_@A4@* px_;
    C_@A7@(C_@A4@* p) : px_(p) {}
    virtual ~C_@A7@();
};
struct C_00862330 {
    virtual ~C_00862330() {}
};
struct C_00862320 : C_00862330 {
};
extern "C" {
void func_000D15C0(const C_00862330& e);
void func_@A8@(void* pn, C_@A4@* p, C_@A4@* q);
}
struct UnkSharedCount {
    C_@A6@* pi_;
    UnkSharedCount(C_@A4@* p) : pi_(0) {
        pi_ = new C_@A7@(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_00862320());
        }
    }
};
struct UnkSharedPtr {
    C_@A4@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A4@* p) : px(p), pn(p) { func_@A8@(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@() {
    return UnkSharedPtr(new C_@A4@());
}
