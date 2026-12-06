#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void HeapStack_Push(s32 n);
extern "C" void HeapStack_Pop();
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
class C_0084A630 {
public:
    s32 f0;
    char pad4[8];
    C_0084A630() : f0(0) {}
    virtual ~C_0084A630();
};
class C_0084A640 : public C_0084A630 {
public:
    C_0084A640() {}
    virtual ~C_0084A640();
};
class C_0084CFB8 : public C_0084A640 {
public:
    f32 f10;
    f32 f14;
    s32 f18;
    s32 pad1C;
    C_0084A2C0 v;
    s32 f30;
    char pad34[0xC];
    C_0084CFB8(f32 a, f32 b, s32 c, const C_0084A2C0& vv) : f10(a), f14(b), f18(c), v(vv), f30(0) {}
    virtual ~C_0084CFB8();
};
class C_0084A720 {
public:
    long use;
    long weak;
    C_0084A720() : use(1), weak(1) {}
    virtual ~C_0084A720();
};
class C_0084CFA0 : public C_0084A720 {
public:
    C_0084CFB8* p;
    C_0084CFA0(C_0084CFB8* q) : p(q) {}
    virtual ~C_0084CFA0();
};
class C_0084A6A0 { public: C_0084A6A0() {} virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: C_0084A6B0() {} virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6B0& e);
struct SCT {
    C_0084A720* pi;
    SCT(C_0084CFB8* p) : pi(0) {
        pi = new C_0084CFA0(p);
        if (pi == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
extern "C" void func_000E9D30(SCT* c, C_0084CFB8* a, C_0084CFB8* b);
struct SPT {
    C_0084CFB8* px;
    SCT pn;
    SPT(C_0084CFB8* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" SPT func_0019F300(const f32& a, const f32& b, const s32& c) {
    HeapStack_Push(2);
    C_0084CFB8* p = new C_0084CFB8(a, b, c, C_0084A2C0(0.0f, 1.0f, 0.0f));
    HeapStack_Pop();
    return SPT(p);
}
