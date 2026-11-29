#include "common.h"
extern "C" void func_001F94C0(void* p);
struct F3 { f32 x, y, z; F3& operator=(const F3& o) { f32 a = o.x, b = o.y, c = o.z; x = a; y = c; z = b; return *this; } };
class C_0084A2C0 { public: F3 f; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct E { F3 p; char pad[0x24]; };
struct S { char p0[4]; s32 n4; s32 n8; char pC[0xB4]; u8 flag; };
struct P { u8 init; char p1[0xF]; char q10[0x10]; V v20; V v30; };
extern "C" char D_007C2DD0[];
extern "C" V func_000DB420(V* d, const void* s);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" void func_001F92E0(V* v, void* q);
extern "C" void func_00290160(S* self, P* p, E* arr) {
    if (self->flag) {
        V v;
        v.f = arr[self->n4].p;
        func_000DB420(&p->v30, &func_000ED2F0(v, p->v20));
        func_000DB420(&p->v20, &v);
        arr[self->n4].p.x = 0.0f;
        arr[self->n4].p.y = 0.0f;
        arr[self->n4].p.z = 0.0f;
    } else {
        if (!p->init) {
            p->v20.f = arr[self->n8].p;
            func_001F92E0(&p->v20, p->q10);
            p->init = 1;
            func_000DB420(&p->v30, D_007C2DD0);
        } else {
            V v;
            v.f = arr[self->n8].p;
            func_001F92E0(&v, p->q10);
            func_000DB420(&p->v30, &func_000ED2F0(v, p->v20));
            func_000DB420(&p->v20, &v);
        }
        E* a = &arr[self->n4];
        E* b = &arr[self->n8];
        a->p.x -= b->p.x;
        a->p.y -= b->p.y;
        a->p.z -= b->p.z;
        arr[self->n8].p.x = 0.0f;
        arr[self->n8].p.z = 0.0f;
        arr[self->n8].p.y = 0.0f;
    }
}
