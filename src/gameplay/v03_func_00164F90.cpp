#include "common.h"
class E {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    char p4[8];
    f32 fC;
    u8 b10;
    char p11[0xF];
    u8 b20;
};
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC() : pi(0) {}
    SC(const SC& o) : pi(o.pi) { if (pi) pi->use++; }
    ~SC() { if (pi) pi->release(); }
};
struct SP {
    E* px;
    SC pn;
    SP() : px(0) {}
    SP(const SP& o) : px(o.px), pn(o.pn) {}
    void swap(SP& o) {
        E* t = px; px = o.px; o.px = t;
        CB* q = pn.pi; pn.pi = o.pn.pi; o.pn.pi = q;
    }
    void reset() { SP().swap(*this); }
};
struct O1 { void* a; void* b; };
struct O2 { E* px; void* pn; };
struct H1 { char b[8]; };
struct H2 { char b[8]; };
struct N {
    char p0[0xC];
    s32 fC;
    union { N* f10; H1 h10; };
    union { SP f18; H2 h18; };
};
extern "C" {
N* func_001653A0(H1* p);
s32 func_00165390(H1* p);
s32 func_00165380(H2* p);
void func_00165350(O1* d, H2* s);
E* func_00165340(void* p);
s32 func_00163F00(E* e);
s32 func_00164730(E* e);
void func_001652C0(O1* p);
void func_000F4810(void* p, s32 n);
void func_000E9BE0(void* d, void* s);
void func_000E85F0(void* p, s32 n);
void func_001652B0(O1* p);
void func_00165280(O1* a, O2* b);
void func_00164F90(N* n, f32* d);
}
static inline void secB(N* c, f32* d) {
    N* g = func_001653A0(&c->h10);
    if (func_00165390(&g->h10)) func_00164F90(func_001653A0(&g->h10), d);
    if (func_00165380(&g->h18) && g->fC == 0) {
        O1 it;
        func_00165350(&it, &g->h18);
        if (!func_00163F00(func_00165340(&it))) {
            if (!func_00164730(func_00165340(&it))) {
                func_00165340(&it)->fC += *d;
                func_00165340(&it)->v5();
                func_001652C0(&it);
            }
        }
        func_000F4810(&it, -1);
    }
}
static inline void rst2(O2* sp) {
    O1 t;
    func_001652B0(&t);
    func_00165280(&t, sp);
    func_000F4810(&t, -1);
}
static inline void secA(N* c, f32* d) {
    if (c->f10) secB(c, d);
    if (*(E* volatile*)&c->f18.px && c->fC == 0) {
        O2 sp;
        sp.px = c->f18.px;
        func_000E9BE0(&sp.pn, &c->f18.pn);
        if (func_00165340(&sp)->b10 == 0 && func_00165340(&sp)->b20 == 0) {
            sp.px->fC += *d;
            sp.px->v5();
            rst2(&sp);
        }
        func_000E85F0(&sp.pn, -1);
    }
}
extern "C" void func_00164F90(N* n, f32* d) {
    N* c = n->f10;
    if (c) secA(c, d);
    if (*(E* volatile*)&n->f18.px && n->fC == 0) {
        SP sp(n->f18);
        if (sp.px->b10 == 0 && sp.px->b20 == 0) {
            sp.px->fC += *d;
            sp.px->v5();
            SP t;
            t.swap(sp);
        }
    }
}
