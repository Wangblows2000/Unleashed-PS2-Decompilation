#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_001F94C0(void*);
struct C_0084A2C0 { f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct UnkSub { u8 a[0x20]; C_0084A2C0 v; u8 b[0x10]; C_0084A2C0 w; u8 c[0x20]; UnkSub() {} };
struct UnkObjBase {
    virtual void unk_v0(); virtual void unk_v1(); virtual void unk_v2(); virtual ~UnkObjBase();
};
struct CC_00163E30 : UnkObjBase { u8 unk[0x60 - 4]; CC_00163E30(); };
struct C_0084B4B0 : CC_00163E30 { C_0084B4B0() {} virtual ~C_0084B4B0(); };
struct C_0084BD20 : C_0084B4B0 { long unk60; C_0084BD20() : unk60(0) {} virtual ~C_0084BD20(); };
struct C_0084E080 : C_0084BD20 {
    u8 unk68;
    u8 unkp[0x70 - 0x69];
    UnkSub s;
    C_0084E080() : unk68(0) {}
    virtual ~C_0084E080();
};
struct C_0084D9D0 : C_0084A720 {
    C_0084E080* px_;
    C_0084D9D0(C_0084E080* p) : px_(p) {}
    virtual ~C_0084D9D0();
};
extern "C" void func_000E9D30(void* pn, C_0084E080* p, C_0084E080* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_0084E080* p) : pi_(0) {
        pi_ = new C_0084D9D0(p);
        if (pi_ == 0) { delete p; func_000D15C0(C_0084A6B0()); }
    }
};
struct UnkSharedPtr {
    C_0084E080* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_0084E080* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_001A59B0() { return UnkSharedPtr(new C_0084E080()); }
