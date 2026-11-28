#include "common.h"
struct S25Mx { f32 m[6]; };
struct S25Q { f32 m[6]; S25Mx* p18; S25Mx* p1c; };
static inline void ident(S25Mx* p) { p->m[0] = 1.0f; p->m[1] = 0.0f; p->m[2] = 0.0f; p->m[3] = 0.0f; p->m[4] = 1.0f; p->m[5] = 0.0f; }
extern "C" void func_0028D5F0(S25Q* q) {
    ident((S25Mx*)q);
    if (q->p18) ident(q->p18);
    if (q->p1c) ident(q->p1c);
}
