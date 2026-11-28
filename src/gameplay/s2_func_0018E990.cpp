#include "common.h"
struct S { char pad[0x534]; f32 t; };
struct F { f32 v; f32 w; };
extern "C" void func_0018E990(S* s, F d) {
    if (s->t > 0.0f) {
        s->t -= d.v;
        if (s->t < 0.0f) s->t = 0.0f;
    }
}
