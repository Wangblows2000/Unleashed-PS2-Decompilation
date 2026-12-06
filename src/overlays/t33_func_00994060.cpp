#include "common.h"
extern "C" void* func_000D6BD0(u32);
extern "C" void HeapStack_Push(s32);
extern "C" void HeapStack_Pop(void);
class C_0086DB50 {
public:
    s32 m0; s32 m4; s32 m8;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    C_0086DB50() : m0(0) {}
    virtual ~C_0086DB50();
};
class C_0086DB10 : public C_0086DB50 {
public:
    C_0086DB10() {}
    virtual ~C_0086DB10();
};
class C_0086DF78 : public C_0086DB10 {
public:
    s32 m10; u8 m14; u8 m15;
    C_0086DF78(s32 a) : m10(a), m14(1), m15(1) {}
    virtual ~C_0086DF78();
};
class C_0086DC10 {
public:
    long use; long weak;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    C_0086DC10() : use(1), weak(1) {}
    virtual ~C_0086DC10();
};
class C_0086DF60 : public C_0086DC10 {
public:
    C_0086DF78* px;
    C_0086DF60(C_0086DF78* p) : px(p) {}
    virtual ~C_0086DF60();
};
class C_0086DFD0 { public: virtual ~C_0086DFD0() {} };
class C_0086DFC0 : public C_0086DFD0 { public: virtual ~C_0086DFC0() {} };
extern "C" void func_000D15C0(const C_0086DFC0&);
extern "C" void func_00993E30(C_0086DC10**, C_0086DF78*, C_0086DF78*);
extern "C" u8 D_0086DB50[];
extern "C" u8 D_0086DB10[];
extern "C" u8 D_0086DF78[];
struct Raw { s32 m0; s32 m4; s32 m8; void* vt; s32 m10; u8 m14; u8 m15; };
struct SP { C_0086DF78* px; C_0086DC10* pn; };
extern "C" void func_00994060(SP* s, s32 a) {
    HeapStack_Push(2);
    Raw* r;
    if ((r = (Raw*)func_000D6BD0(0x18)) != 0) {
        r->vt = D_0086DB50;
        r->m0 = 0;
        r->vt = D_0086DB10;
        r->vt = D_0086DF78;
        r->m10 = a;
        r->m14 = 1;
        r->m15 = 1;
    }
    C_0086DF78* p = (C_0086DF78*)r;
    HeapStack_Pop();
    s->px = p;
    s->pn = 0;
    C_0086DC10* q = new C_0086DF60(p);
    s->pn = q;
    if (q == 0) {
        delete p;
        func_000D15C0(C_0086DFC0());
    }
    func_00993E30(&s->pn, p, p);
}
