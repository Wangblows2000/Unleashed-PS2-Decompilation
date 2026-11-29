#include "common.h"
struct E0034C850 { char pad[0x2C]; s32 v; };
struct S0034C850 { char pad[0x10]; u32 n; E0034C850* e; };
extern "C" s32 func_0034C850(S0034C850* s) {
    s32 sum = 0;
    for (u32 i = 0; i < s->n; i++) sum += s->e[i].v;
    return sum;
}
