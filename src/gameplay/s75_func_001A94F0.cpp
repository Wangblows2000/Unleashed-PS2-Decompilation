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
struct CC_00161C20 { virtual void v0(); u8 pad[0x54]; CC_00161C20(); };
struct C_0084D5F0 : CC_00161C20 { C_0084D5F0() {} virtual ~C_0084D5F0(); };
struct UnkSub { C_0084D5F0 m; UnkSub() {} };
struct UnkObjBase {
    virtual void unk_v0(); virtual void unk_v1(); virtual void unk_v2(); virtual ~UnkObjBase();
};
struct CC_00163E30 : UnkObjBase { u8 unk[0x60 - 4]; CC_00163E30(); };
struct C_0084B4B0 : CC_00163E30 { C_0084B4B0() {} virtual ~C_0084B4B0(); };
struct C_0084BD20 : C_0084B4B0 { long unk60; C_0084BD20() : unk60(0) {} virtual ~C_0084BD20(); };
struct C_00853520 : C_0084BD20 {
    s32 a, b;
    UnkSub m;
    C_00853520() : a(0), b(0) {}
    virtual ~C_00853520();
};
struct C_0084D5D0 : C_0084A720 {
    C_00853520* px_;
    C_0084D5D0(C_00853520* p) : px_(p) {}
    virtual ~C_0084D5D0();
};
extern "C" void func_000E9D30(void* pn, C_00853520* p, C_00853520* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00853520* p) : pi_(0) {
        pi_ = new C_0084D5D0(p);
        if (pi_ == 0) { delete p; func_000D15C0(C_0084A6B0()); }
    }
};
struct UnkSharedPtr {
    C_00853520* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00853520* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_001A94F0() { return UnkSharedPtr(new C_00853520()); }
