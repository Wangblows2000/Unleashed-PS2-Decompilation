// near miss: 2/41, base s+i*16 CSEd into s4; original recomputes per block (3 extra sll/addu)
#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct E { u8 f; char pad[3]; s32 b; void* p; s32 d; };
struct S { char pad[0x104]; E e[1]; };
static inline void rel(void*& p) { if (p) { func_000D6BF0(p); p = 0; } }
extern "C" void func_000E2500(S* s) {
    s32 i = 0;
    goto test;
body:
    {
        E* e = &s->e[i];
        if (e && e->f) {
            void** pp = &s->e[i].p;
            if (s->e[i].p) {
                func_000D6BF0(s->e[i].p);
                s->e[i].p = 0;
            }
            e->f = 0;
            s->e[i].b = 0;
            *pp = 0;
            s->e[i].d = 0;
        }
    }
    i++;
test:
    if (i < 1) goto body;
}
