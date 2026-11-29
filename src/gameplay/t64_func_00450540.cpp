#include "common.h"
struct E { s32 a, b, c, d; };
struct S { char pad[0x94]; s32 n; E* e; };
extern "C" void func_000D6C10(void* p);
extern "C" E* func_000D6BE0(s32 n);
inline void dd(void* p) { if (p) func_000D6C10(p); }
extern "C" void func_00450540(S* s, s32 n) {
    if (s->e) {
        if (s->e) { func_000D6C10(s->e); s->e = 0; }
    }
    s->e = 0;
    s->n = n;
    s->e = func_000D6BE0(n * 16);
    for (s32 i = 0; i < s->n; i++) {
        s->e[i].a = -1;
        s->e[i].b = 0;
        s->e[i].c = 0;
        s->e[i].d = 0;
    }
}
