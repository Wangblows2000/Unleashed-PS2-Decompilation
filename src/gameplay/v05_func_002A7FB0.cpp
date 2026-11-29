#include "common.h"
extern "C" f32 fabsf(f32);
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
class CB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref_copy() { ++use; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } } };
struct SP { void* px; CB* pn; SP(const SP&); ~SP() { if (pn) pn->release(); } };
struct Self { char pad[0x5C]; void* px; CB* pn; f32 f64; f32 f68; u8 b6C; };
struct O { char pad[0x114]; void* p114; };
extern "C" O* func_00170A40(Self* s, void* a);
extern "C" SP func_00237630(void* a, void* b);
extern "C" void func_00238EC0(void* p, void* a);
extern "C" void func_00238FC0(void* p, void* a);
extern "C" V func_0016DE60(O* o);
extern "C" f32 func_00238B10(void* p, f32 k, const V& v);
extern "C" void func_002384D0(void* p, f32 k);
extern "C" void func_002385B0(void* p, f32 k, const V& v, int n);
extern "C" void func_002383A0(void* p, V* a, V* b, V* c);
extern "C" V func_001F9310(V* a, V* b);
extern "C" V func_000DB420(V* a, const V& b);
extern "C" V func_000ED2F0(V* a, const V& b);
extern "C" f32 func_001F9300(const V& a, V* b);
extern "C" int func_00167510(void* p, void** a, f32* b, int n);
extern "C" f32 func_00167660(void* p);
extern "C" f32 D_00873220;
extern "C" V func_0016F6D0(f32 k, V* v);
extern "C" void func_00183560(O* o, const V& v);
extern "C" void func_00183660(O* o);
extern "C" void func_002A7FB0(Self* s, void* a1, void** a2, void* a3, void* t0, void* t1, f32 f) {
    void* q;
    f32 w;
    O* o = func_00170A40(s, a1);
    {
        SP r = func_00237630(*a2, a3);
        s->px = r.px;
        CB* tmp = r.pn;
        if (tmp != s->pn) {
            if (tmp) tmp->add_ref_copy();
            if (s->pn) s->pn->release();
            s->pn = tmp;
        }
    }
    func_00238EC0(s->px, t0);
    func_00238FC0(s->px, t1);
    s->f64 = f;
    f32 k = func_00238B10(s->px, 1.0f, func_0016DE60(o));
    func_002384D0(s->px, k);
    func_002385B0(s->px, 1.0f, func_0016DE60(o), 0);
    V a, b, c;
    func_002383A0(s->px, &a, &b, &c);
    V d;
    func_000DB420(&d, func_001F9310(&b, &c));
    s->f68 = fabsf(func_001F9300(func_000ED2F0(&a, func_0016DE60(o)), &d));
    s->b6C = 0;
    f32 sc;
    if (func_00167510(o->p114, &q, &w, 0x109)) sc = w * func_00167660(q);
    else sc = D_00873220;
    func_00183560(o, func_0016F6D0(sc, &b));
    func_00183660(o);
}
