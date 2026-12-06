#include "common.h"
class Cnt { public: long use; long weak; virtual void v0(); virtual void v1(); virtual void v2(); };
struct SC {
  Cnt* c;
  SC() {}
  SC(const SC& o) : c(o.c) { if (c) c->use++; }
  ~SC() { Cnt* x = c; if (x) { if (--x->use == 0) { x->v1(); if (--x->weak == 0) x->v2(); } } }
};
struct SP { void* p; SC sc; SP() {} SP(const SP& o) : p(o.p), sc(o.sc) {} };
class CVector {
public:
    f32 x, y, z;
    virtual ~CVector() {}
};
struct V3 {
    f32 x, y, z;
    V3(const CVector& c) : x(c.x), y(c.y), z(c.z) {}
};
struct V3b { f32 x, y, z; };
class CO_000DCC90_000D2760 {
public:
    u32 w0; char c[4]; u32 p;
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
class boost_any_placeholder { public: virtual ~boost_any_placeholder(); };
class boost_any_holder_bool : public boost_any_placeholder {
public:
    u8 b4;
    boost_any_holder_bool(const u8& c) : b4(c) {}
    virtual ~boost_any_holder_bool();
};
struct H { boost_any_placeholder* p; };
struct R { char pad[0xC]; H h; };
class P {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(Str*);
    char pad[0xD0 - 4];
    void* pD0;
};
struct T { char pad[0x28]; char f28[0xC4 - 0x28]; char fC4[2]; u8 bC6; };
extern "C" char D_007B75E0[], D_007ADF30[], D_007B75E8[], D_007B75F0[];
extern "C" P* func_00164070();
extern "C" CVector func_0016DE60(P*);
extern "C" SP func_001B80E0(V3*, V3b*, f32*, f32*, void*, bool*, bool*);
extern "C" void* __dynamic_cast(void*, s32, void*, void*, s32);
extern "C" R* func_001761D0(void*, Str*);
extern "C" void func_001C6F00(void*, void*, void*);
extern "C" void func_001B7950(T* t, void* a, V3b* pos, f32 k) {
    // TENTATIVE: 8-byte flag block; layout inferred only from the stack offsets of the two flags.
    struct Fl { char pad[6]; bool f1; bool f0; } fl;
    P* p = func_00164070();
    V3 b(func_0016DE60(p));
    V3b c = *pos;
    fl.f1 = true;
    fl.f0 = false;
    SP r = func_001B80E0(&b, &c, &k, &k, t->fC4, &fl.f0, &fl.f1);
    void* q = __dynamic_cast(p->pD0, 0x1C, D_007B75E0, D_007ADF30, 0);
    {
        Str s(D_007B75E8);
        H* h = &func_001761D0(t->f28, &s)->h;
        boost_any_placeholder* n = new boost_any_holder_bool(t->bC6);
        boost_any_placeholder* old = h->p;
        h->p = n;
        delete old;
    }
    func_001C6F00(q, r.p, a);
    {
        Str s2(D_007B75F0);
        p->v35(&s2);
    }
}
