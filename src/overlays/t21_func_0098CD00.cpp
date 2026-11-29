#include "common.h"
struct T { u8 p0[0xA50]; s32 unkA50; };
static inline f32 inner(T* s) {
    f32 r = 0.0f;
    switch (s->unkA50) {
    case 0: r = 120.0f; break;
    case 1: r = 100.0f; break;
    case 2: r = 80.0f; break;
    }
    return r;
}
extern "C" f32 func_0098CD00(T* s) {
    f32 r = 0.0f;
    switch (s->unkA50) {
    case 0: r = 300.0f + inner(s); break;
    case 1: r = 350.0f + inner(s); break;
    case 2: r = 400.0f + inner(s); break;
    }
    return r;
}
