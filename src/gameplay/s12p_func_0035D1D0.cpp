/*
 * func_0035D1D0 -- SLUS_218.46, 0x0035D1D0, 1232 bytes. Names are placeholders.
 * Object update using the shared_ptr-held helper from func_001DC820; integrates self+0x70/0x74.
 * TENTATIVE: all types and meanings.
 */
#include "common.h"
class Cnt { public: s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct H;
struct SP {
    H* px;
    Cnt* pn;
    ~SP() {
        Cnt* c = pn;
        if (c) {
            if (--c->use == 0) {
                c->dispose();
                if (--c->weak == 0) c->destroy();
            }
        }
    }
};
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_001F9760(C_0084A2C0* v, const C_0084A2C0* o);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct O { char pad[0x114]; void* p114; };
struct S { char pad[0x60]; V v60; f32 f70; f32 f74; };
struct P { char pad[0xC]; f32 fc; };
extern "C" const V D_007C2DD0;
extern "C" f32 D_008733A0;
extern "C" O* func_00170A40(S* self);
extern "C" s32 func_001DD5C0(O* o);
extern "C" void func_001DCE50(O* o, s32 n);
extern "C" SP func_001DC820(O* o);
extern "C" f32 func_0017F480(O* o);
extern "C" void func_001873A0(O* o, f32 a, f32 b);
extern "C" V func_0016DE60(O* o);
extern "C" void func_002383A0(H* h, V* a, V* b, V* c);
extern "C" V func_00183720(O* o);
extern "C" P* func_001DCE00(O* o);
extern "C" V func_001F93C0(const V& v);
extern "C" V func_0016F6D0(const V& v, f32 f);
extern "C" V func_0016F6E0(const V& v, f32 f);
extern "C" V func_0016F6F0(const V& v, f32 f);
extern "C" V func_000DB420(V& a, const V& b);
extern "C" V func_00238C50(H* h, const V& v);
extern "C" void func_002382E0(H* h, f32 f);
extern "C" f32 func_00238420(H* h);
extern "C" f32 func_00238390(H* h);
extern "C" void func_00238430(H* h, V* v);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" f32 func_001F93A0(const V& v);
extern "C" s32 func_00167510(void* p, s32* h, f32* k, s32 n);
extern "C" f32 func_00167660(s32 h);
extern "C" void func_001F92E0(V& a, const V& b);
extern "C" void func_001832D0(O* o, const V& v);
extern "C" void func_001835F0(O* o, const V& v);
extern "C" void func_00183F10(O* o);
extern "C" void func_001733F0(S* self);
extern "C" void func_001701F0(S* self, f32 f, s32 n);
extern "C" void func_001859B0(O* o, const V& v);
inline f32 lim(O* o) {
    s32 h;
    f32 k;
    if (func_00167510(o->p114, &h, &k, 0x62)) return k * func_00167660(h);
    return D_008733A0;
}
extern "C" void func_0035D1D0(S* self) {
    O* o = func_00170A40(self);
    if (!func_001DD5C0(o)) {
        func_001DCE50(o, 1);
        return;
    }
    H* a = func_001DC820(o).px;
    func_001873A0(o, func_0017F480(o), 0.0f);
    bool fail = false;
    V c = func_0016DE60(o);
    V d;
    V e;
    V f;
    V g;
    V h;
    V i;
    func_002383A0(a, &d, &e, &f);
    V n(D_007C2DD0);
    V m = func_00183720(o);
    f32 r = func_001DCE00(o)->fc;
    func_000DB420(m, func_0016F6D0(func_001F93C0(m), r));
    {
        V s = func_00238C50(a, m);
        func_002382E0(a, s.x * func_0017F480(o));
        f32 len = func_00238420(a);
        func_002383A0(a, &g, &h, &i);
        if (len <= 0.0f || !(len < func_00238390(a))) {
            V t;
            func_00238430(a, &t);
            func_000DB420(g, func_000ED300(c, func_0016F6D0(t, s.x * func_0017F480(o))));
            fail = true;
        }
    }
    f32 l = func_001F93A0(self->v60);
    self->f70 = self->f70 - l * func_0017F480(o);
    if (self->f70 < -lim(o)) self->f70 = -lim(o);
    if (!fail) func_001F92E0(g, func_0016F6E0(h, self->f74));
    self->f74 = self->f74 + self->f70 * func_0017F480(o);
    {
        V w = func_0016F6E0(h, self->f70);
        func_000DB420(n, func_0016F6F0(func_000ED2F0(g, c), func_0017F480(o)));
        func_001F92E0(n, w);
    }
    func_001832D0(o, n);
    func_001835F0(o, h);
    func_00183F10(o);
    func_001733F0(self);
    func_001701F0(self, func_0017F480(o), 0);
    func_001859B0(o, i);
    if (fail) func_001DCE50(o, 1);
}
