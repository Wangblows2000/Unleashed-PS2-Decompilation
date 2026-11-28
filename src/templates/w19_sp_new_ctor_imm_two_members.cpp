// Family template: boost::shared_ptr<T>(new T) by value, T = out-of-line base ctor CC_@A1@((s16)@N1@), own vtable C_@A0@ (inline ctor stores it). Two embedded members cleared by func_@A6@ with vptr stores. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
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
extern "C" void func_000D15C0(const C_0084A6A0& e);
struct UnkObjBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~UnkObjBase();
};
struct CC_@A1@ : UnkObjBase {
    u8 unk[0x70 - 4];
    CC_@A1@(s32 a);
};
struct C_@A0@;
extern u8 D_@A5@[];
extern "C" void func_@A6@(u8* m);
struct C_@A0@ : CC_@A1@ {
    u8 unkt[@N2@ - 0x70];
    C_@A0@() : CC_@A1@((s16)@N1@) {
        *(volatile u32*)((u8*)this + 0x7C) = (u32)D_@A5@;
        func_@A6@((u8*)this + 0x70);
        *(volatile u32*)((u8*)this + 0x8C) = (u32)D_@A5@;
        func_@A6@((u8*)this + 0x80);
        *(u32*)((u8*)this + 0x98) = 0;
        *(u32*)((u8*)this + 0x9C) = 0;
    }
    virtual ~C_@A0@();
};
struct C_@A2@ : C_0084A720 {
    C_@A0@* px_;
    C_@A2@(C_@A0@* p) : px_(p) {}
    virtual ~C_@A2@();
};
extern "C" void func_000E9D30(void* pn, C_@A0@* p, C_@A0@* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_@A0@* p) : pi_(0) {
        pi_ = new C_@A2@(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_@A0@* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_@A0@* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_@SELF@() {
    return UnkSharedPtr(new C_@A0@());
}
