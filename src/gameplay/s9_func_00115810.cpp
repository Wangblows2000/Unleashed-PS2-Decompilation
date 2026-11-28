#include "common.h"
struct B { char pad[8]; s32 n; };
struct T { s32 a; B* b; char* c; char pad[0x14-0xC]; s32 mx; };
extern "C" s32 func_00115810(T* t, s32 a, s32 n) {
    if (n > 0 && n < 0x20) {
        t->a = 0;
        return 0;
    }
    t->a = a;
    t->b = (B*)a;
    t->c = (char*)a + 0x20;
    for (s32 i = 0; i < t->b->n; i++) {
        s32 v = *(s16*)(t->c + i * 0xA0);
        if (v >= t->mx) t->mx = v + 1;
    }
    return 1;
}
