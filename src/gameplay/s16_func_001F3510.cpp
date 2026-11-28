#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* p);
struct P { char pad[0x44]; int f44; };
struct E { char pad[0x10]; P* p; f32 f; int idx; char pad2[0x4]; };
struct S { char pad[0x30]; E e[0x40]; int n; int base; };
extern "C" void func_001F3510(S* s, P* p, f32 f) {
    E* e = &s->e[s->n];
    func_000DB420(e);
    e->f = f;
    e->p = p;
    e->idx = s->n;
    p->f44 = s->base + s->n;
    s->n++;
}
