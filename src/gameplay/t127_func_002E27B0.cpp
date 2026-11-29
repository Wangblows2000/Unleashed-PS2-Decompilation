#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D6BF0(void*);
class UnkVirt_002E27B0 { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
typedef UnkVirt_002E27B0 Cnt;
static inline void rel(Cnt* c) { if (--c->use == 0) { c->dispose(); if (--c->weak == 0) c->destroy(); } }
struct SC {
    Cnt* pi;
    SC() : pi(0) {}
    ~SC() { if (pi) rel(pi); }
    SC& operator=(const SC& r) {
        Cnt* tmp = r.pi;
        if (tmp != pi) { if (tmp) ++tmp->use; if (pi) rel(pi); pi = tmp; }
        return *this;
    }
};
struct SP {
    void* px; SC pn;
    SP() : px(0) {}
    SP& operator=(const SP& r) { px = r.px; pn = r.pn; return *this; }
};
struct H;
struct Impl {
    H* owner; SP a; SP b; s32 m14;
    Impl(H* o, const Impl& s) { owner = o; a = s.a; m14 = s.m14; }
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
    static void operator delete(void* p) { func_000D6BF0(p); }
};
struct H {
    Impl* p;
    H(const H& o) { p = new Impl(this, *o.p); }
    ~H() { delete p; }
};
struct Str { u32 f; char buf[4]; char* ptr; const char* c_str() const { return (f & 1) ? ptr : (const char*)this + 1; } };
extern "C" void* func_002E2A80(H*);
extern "C" s32 func_000FDBD0(void*, const char*);
extern "C" int func_002E27B0(H* out, H* src, Str* s) {
    H tmp(*src);
    tmp.p->m14 = func_000FDBD0(func_002E2A80(&tmp), s->c_str());
    out->p = new Impl(out, *tmp.p);
    return 0;
}
