#include "common.h"
struct UnkObj { u32 unk0; u32 unk1; };
extern "C" void func_00235FD0(void* p, int f);
extern "C" void func_000D6BF0(void* p);
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_00850CF0 : C_0084A720 {
    UnkObj* px_;
    C_00850CF0(UnkObj* p) : px_(p) {}
    virtual ~C_00850CF0();
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
extern "C" void func_000D15C0(const C_0084A6A0& e);
struct CC_00235CB0 {
    C_0084A720* pi_;
    CC_00235CB0(UnkObj* p);
};
CC_00235CB0::CC_00235CB0(UnkObj* p) : pi_(0) {
    pi_ = new C_00850CF0(p);
    if (pi_ == 0) {
        if (p) { char* q = (char*)p + 4; if (q) { if (q) func_00235FD0(q, 0); } func_000D6BF0(p); }
        func_000D15C0(C_0084A6B0());
    }
}
