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
struct B0 { int z; int pad[2]; virtual ~B0() {} };
struct C_0084A630 { int z; int pad[2]; C_0084A630() : z(0) {} virtual ~C_0084A630() {} };
struct C_0084A640 : C_0084A630 { virtual ~C_0084A640() {} };
struct C_00854078 : C_0084A640 { int v; int pad2[2]; C_00854078(int s) : v(s) {} virtual ~C_00854078() {} };
struct C_00854060 : C_0084A720 {
    C_00854078* px_;
    C_00854060(C_00854078* p) : px_(p) {}
    virtual ~C_00854060() {}
};
extern "C" void func_000E9D30(void* pn, C_00854078* p, C_00854078* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00854078* p) : pi_(0) {
        pi_ = new C_00854060(p);
        if (pi_ == 0) { delete p; func_000D15C0(C_0084A6B0()); }
    }
};
struct UnkSharedPtr {
    C_00854078* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00854078* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0031F440(int s) { HeapStack_Push(2); C_00854078* p = new C_00854078(s); HeapStack_Pop(); return UnkSharedPtr(p); }
