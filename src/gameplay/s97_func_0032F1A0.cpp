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
struct C_0084A630 { int z; int pad[2]; C_0084A630() : z(0) {} virtual ~C_0084A630() {} };
struct C_0084A600 : C_0084A630 { virtual ~C_0084A600() {} };
struct C_00854628 : C_0084A600 { int b; int c; C_00854628(int q, int r) : b(q), c(r) {} virtual ~C_00854628() {} };
struct C_00854610 : C_0084A720 {
    C_00854628* px_;
    C_00854610(C_00854628* p) : px_(p) {}
    virtual ~C_00854610() {}
};
extern "C" void func_000E9D30(void* pn, C_00854628* p, C_00854628* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00854628* p) : pi_(0) {
        pi_ = new C_00854610(p);
        if (pi_ == 0) { delete p; func_000D15C0(C_0084A6B0()); }
    }
};
struct UnkSharedPtr {
    C_00854628* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00854628* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0032F1A0(int* q, int r) { HeapStack_Push(2); C_00854628* p = new C_00854628(*q, r); HeapStack_Pop(); return UnkSharedPtr(p); }
