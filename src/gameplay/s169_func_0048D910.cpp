#include "common.h"
struct E { char pad[0x2EC]; s32 f2EC; };
struct S { char pad[0xC]; E** arr; u32 n; };
extern "C" int func_0048D910(S* s) {
    u32 n = s->n;
    for (u32 i = 0; i < n; i++) {
        int b = (~s->arr[i]->f2EC != 0);
        if (b) return 1;
    }
    return 0;
}
