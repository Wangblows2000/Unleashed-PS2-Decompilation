#include "common.h"
extern "C" void HeapStack_Push(s32 n);
extern "C" void HeapStack_Pop();
class CC_000F98C0 {
public:
    u32 f0;
    u32 f4;
    char* p;
    CC_000F98C0(const CC_000F98C0& o);
    ~CC_000F98C0() { if (f0 & 1) operator delete(p); }
};
class CC_001F0A30 {
public:
    char pad[0xC];
    virtual ~CC_001F0A30();
    char pad10[0x30];
    CC_001F0A30(CC_000F98C0 a, CC_000F98C0 b, void* c);
};
class C_0084A720 {
public:
    long use;
    long weak;
    C_0084A720() : use(1), weak(1) {}
    virtual ~C_0084A720();
};
class C_0084F190 : public C_0084A720 {
public:
    CC_001F0A30* p;
    C_0084F190(CC_001F0A30* q) : p(q) {}
    virtual ~C_0084F190();
};
class C_0084A6A0 { public: C_0084A6A0() {} virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: C_0084A6B0() {} virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6B0& e);
struct SCT {
    C_0084A720* pi;
    SCT(CC_001F0A30* p) : pi(0) {
        pi = new C_0084F190(p);
        if (pi == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
extern "C" void func_000E9D30(SCT* c, CC_001F0A30* a, CC_001F0A30* b);
struct SPT {
    CC_001F0A30* px;
    SCT pn;
    SPT(CC_001F0A30* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" SPT func_001F07B0(const CC_000F98C0& a, const CC_000F98C0& b, void* c) {
    HeapStack_Push(2);
    CC_001F0A30* p = new CC_001F0A30(a, b, c);
    HeapStack_Pop();
    return SPT(p);
}
