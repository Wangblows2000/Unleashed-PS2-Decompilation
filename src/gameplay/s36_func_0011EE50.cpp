#include "common.h"
struct S36A { char pad[0x34]; s32 n; };
struct S36B { s32 a; s32 b; };
struct S36C { char pad[0x1C]; s32 cnt; };
struct S36D { s32 a; S36C* c; };
extern "C" S36D* func_00157790(S36A*, s32);
extern "C" s32 func_0011E720(S36A*, S36D*, s32, s32, s32);
extern "C" s32 func_0011EE50(S36A* self) {
    s32 r = -1;
    S36D* a = func_00157790(self, self->n);
    S36B* b = (S36B*)func_00157790(self, self->n + 1);
    s32 cnt = a->c->cnt;
    if (cnt > 1) {
        if (b->a == 0x08000100 || b->a == 0x08000200) r = 2;
        if (!func_0011E720(self, a, 0, cnt - 1, r)) return -1;
    }
    return 0;
}
