#include "common.h"
struct S { char pad[0x7C]; int f7C; };
extern "C" f32 func_00447410(S* s, f32 a, f32 b) {
    f32 r = 0.0f;
    if (s->f7C == 0 && a < 0.0f) {
        r = a * b;
    } else if (s->f7C == 1 && a >= 0.0f) {
        r = a * b;
    }
    return r;
}
