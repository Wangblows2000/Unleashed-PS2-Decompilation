#include "common.h"
extern "C" f32 fabsf(f32);
struct S { char pad[0x20]; f32 f20; };
extern "C" int func_00447B60(S* s) {
    if (s->f20 == 0.0f) return 1;
    s->f20 = s->f20 * 0.9f;
    if (fabsf(s->f20) < 0.01f) {
        s->f20 = 0.0f;
        return 1;
    }
    return 0;
}
