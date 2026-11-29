#include "common.h"
struct Node { char h[0x10]; char val[4]; };
struct It { Node* p; It() {} It(const It& o) : p(o.p) {} };
struct Sc { char p0[4]; Node hdr; char p18[8]; Sc* f20; };
extern "C" It func_00167780(Sc*, const s32*);
extern "C" f32* func_00167E80(void*);
extern "C" It func_001892E0(Sc*);
extern "C" It func_00189320(Sc*);
extern "C" It func_00189330(Sc*, const s32*);
extern "C" Sc* func_001673E0(void*);
extern "C" s32 func_001673F0(void*);
extern "C" s32 func_00189300(It*, It*);
extern "C" char* func_001892F0(It*);
extern "C" void func_00189140(Sc* s, s32 k, const f32* v) {
    It i = func_00167780(s, &k);
    if (i.p != &s->hdr) {
        { f32* d = func_00167E80(i.p->val); *d = *v; }
        return;
    }
    if (!s->f20) return;
    {
        s32 k2 = k;
        Sc* p = s->f20;
        It i2 = func_00167780(p, &k2);
        It e2 = func_001892E0(p);
        if (i2.p != e2.p) {
            { f32* d = func_00167E80(i2.p->val); *d = *v; }
            return;
        }
        if (!p->f20) return;
        {
            s32 k3 = k2;
            Sc* q = p->f20;
            It i3 = func_00167780(q, &k3);
            It e3 = func_00189320(q);
            if (i3.p != e3.p) {
                { f32* d = func_00167E80(i3.p->val); *d = *v; }
                return;
            }
            if (!q->f20) return;
            {
                s32 k4 = k3;
                Sc* r = func_001673E0(&q->f20);
                It i4 = func_00189330(r, &k4);
                It e4 = func_00189320(r);
                if (func_00189300(&i4, &e4)) {
                    { f32* d = func_00167E80(func_001892F0(&i4) + 4); *d = *v; }
                    return;
                }
                if (func_001673F0(&r->f20)) func_00189140(func_001673E0(&r->f20), k4, v);
            }
        }
    }
}
