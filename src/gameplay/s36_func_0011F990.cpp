#include "common.h"
struct S36A { char pad[0x34]; s32 n; };
struct S36L { char pad[0x18]; char* arr; s32 cnt; };
struct S36E { s32 a; S36L* l; };
extern "C" S36E* func_00157790(S36A*, s32);
extern "C" void func_001576B0(S36A*, void*);
extern "C" s32 func_0011AD00(S36A*, s32, s32, s32);
extern "C" s32 func_0011F990(S36A* self) {
    s32 i;
    S36L* l = func_00157790(self, self->n + 1)->l;
    s32 cnt = l->cnt;
    func_001576B0(self, func_00157790(self, self->n));
    for (i = 0; i < cnt; i++) func_001576B0(self, l->arr + i * 8);
    if (func_0011AD00(self, cnt, 1, 0) >= 0) return 1;
    return -1;
}
