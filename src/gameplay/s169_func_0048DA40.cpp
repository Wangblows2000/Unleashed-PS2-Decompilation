#include "common.h"
struct E { char pad[0x2C4]; s32 f2C4; char pad2[0x2D8 - 0x2C8]; s32 f2D8; };
struct S { char pad[0xC]; E** arr; u32 n; };
extern "C" void func_0048DA40(S* s, s32 a, s32 b) {
    for (u32 i = 0; i < s->n; i++) {
        E* e = s->arr[i];
        e->f2C4 = a;
        e->f2D8 = b;
    }
}
