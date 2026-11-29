#include "common.h"
struct E { char pad[0x48]; s32 f48; char pad2[0x50 - 0x4C]; };
struct A { E* p; };
struct S { char pad[0xB8]; u32 n; A a; };
extern "C" s32 func_00346640(S* s, s32 v) {
    s32 cnt = 0;
    u32 n;
    for (u32 i = 0; i < (n = s->n); i++) {
        A* a = &s->a;
        E* e = &a->p[i];
        if (v == e->f48) cnt++;
    }
    return cnt;
}
