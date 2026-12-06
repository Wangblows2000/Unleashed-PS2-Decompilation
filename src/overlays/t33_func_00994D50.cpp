#include "common.h"
extern "C" void* func_000D6BD0(u32);
struct C_0086DC28;
extern "C" void func_001F94C0(C_0086DC28*);
struct C_0086DC28 {
    f32 x; f32 y; f32 z;
    C_0086DC28() { func_001F94C0(this); }
    virtual ~C_0086DC28() {}
};
class CO_00163E30_00992D80 {
public:
    CO_00163E30_00992D80();
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CO_00163E30_00992D80();
};
class C_0086D810 : public CO_00163E30_00992D80 {
public:
    C_0086D810() {}
    virtual ~C_0086D810();
};
class C_0086DA90 : public C_0086D810 {
public:
    char p0[0x80 - 0x4];
    C_0086DC28 m80;
    C_0086DC28 m90;
    char p1[0x10];
    C_0086DC28 mb0;
    C_0086DC28 mc0;
    C_0086DC28 md0;
    C_0086DC28 me0;
    char p2[0x10];
    C_0086DC28 m100;
    C_0086DC28 m110;
    char p3[0x130 - 0x120];
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    C_0086DA90() {}
    virtual ~C_0086DA90();
};
class C_0086DC10 {
public:
    long use; long weak;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    C_0086DC10() : use(1), weak(1) {}
    virtual ~C_0086DC10();
};
class C_0086DE60 : public C_0086DC10 {
public:
    C_0086DA90* px;
    C_0086DE60(C_0086DA90* p) : px(p) {}
    virtual ~C_0086DE60();
};
class C_0086DFD0 { public: virtual ~C_0086DFD0() {} };
class C_0086DFC0 : public C_0086DFD0 { public: virtual ~C_0086DFC0() {} };
extern "C" void func_000D15C0(const C_0086DFC0&);
extern "C" void func_00993E30(C_0086DC10**, C_0086DA90*, C_0086DA90*);
extern "C" u8 D_0086D810[];
extern "C" u8 D_0086DA90[];
extern "C" u8 D_0086DC28[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
static inline void initv(u8* q) { *(void**)(q + 0xC) = D_0086DC28; func_001F94C0((C_0086DC28*)q); }
struct SP { C_0086DA90* px; C_0086DC10* pn; };
extern "C" void func_00994D50(SP* s) {
    u8* r;
    if ((r = (u8*)func_000D6BD0(0x130)) != 0) {
        CStateMachineBase_CStateBase_Construct(r);
        *(void**)r = D_0086D810;
        *(void**)r = D_0086DA90;
        initv(r + 0x80);
        initv(r + 0x90);
        initv(r + 0xB0);
        initv(r + 0xC0);
        initv(r + 0xD0);
        initv(r + 0xE0);
        initv(r + 0x100);
        initv(r + 0x110);
    }
    C_0086DA90* p = (C_0086DA90*)r;
    s->px = p;
    s->pn = 0;
    C_0086DC10* q = new C_0086DE60(p);
    s->pn = q;
    if (q == 0) {
        delete p;
        func_000D15C0(C_0086DFC0());
    }
    func_00993E30(&s->pn, p, p);
}
