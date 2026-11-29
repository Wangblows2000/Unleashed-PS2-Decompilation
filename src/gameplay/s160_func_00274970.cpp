#include "common.h"
struct S { f32 f; s32 p; };
extern "C" s32 func_00274970(S* s, f32 d) {
    if (s->p) {
        f32 x = s->f - d;
        s->f = x;
        if (x <= 0.0f) { s32 r = s->p; s->p = 0; return r; }
    }
    return 0;
}
