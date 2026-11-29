#include "common.h"
extern "C" f32 fabsf(f32);
struct T17O987820 { u8 pad0[0xAD0]; f32 unkAD0; };
extern "C" void func_00987820(T17O987820* s) {
    f32 v = s->unkAD0;
    if (v != 0.0f) {
        if (fabsf(v) <= 0.3f) {
            s->unkAD0 = 0.0f;
        } else {
            s->unkAD0 += (v > 0.0f) ? -0.3f : 0.3f;
        }
    }
}
