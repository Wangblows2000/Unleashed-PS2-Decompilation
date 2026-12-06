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
extern "C" void HeapStack_Push(int a);
extern "C" void HeapStack_Pop();
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_000D2760(void* d, int f);
struct Tmp { char pad[12]; Tmp(void* s) { func_000DCC90(this, s); } ~Tmp() { func_000D2760(this, -1); } };
class CC_001FCC30 { public: char pad[0xC]; virtual ~CC_001FCC30() {} char pad2[0x28 - 0x10]; CC_001FCC30(const Tmp& a, const Tmp& b); };
struct C_0084F5E0 : C_0084A720 {
    CC_001FCC30* px_;
    C_0084F5E0(CC_001FCC30* p) : px_(p) {}
    virtual ~C_0084F5E0() {}
};
extern "C" void func_000E9D30(void* pn, CC_001FCC30* p, CC_001FCC30* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(CC_001FCC30* p) : pi_(0) {
        pi_ = new C_0084F5E0(p);
        if (pi_ == 0) { delete p; func_000D15C0(C_0084A6B0()); }
    }
};
struct UnkSharedPtr {
    CC_001FCC30* px;
    UnkSharedCount pn;
    UnkSharedPtr(CC_001FCC30* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0031F5D0(void* a, void* b) { HeapStack_Push(2); CC_001FCC30* p = new CC_001FCC30(Tmp(a), Tmp(b)); HeapStack_Pop(); return UnkSharedPtr(p); }
