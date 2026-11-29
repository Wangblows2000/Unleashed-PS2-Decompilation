#include "common.h"
struct S { char p[0x84]; s32 a[8]; };
extern "C" s32 func_0038BC20(S* s, s32* v) {
    for (s32 i = 0; i < 8; i++) {
        if (s->a[i] == *v) { s->a[i] = -1; return 1; }
    }
    return 0;
}
