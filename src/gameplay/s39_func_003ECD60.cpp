#include "common.h"
struct O { u32 f0; u32 p4; u32 f8; };
extern "C" f32 D_008709A8;
extern "C" void func_003ECD60(O* s, u32 a, f32 t) {
    s->f0 = a;
    u32 n = (u32)(60.0f * t / D_008709A8);
    s->f8 = 0;
    for (u32 i = 0; i <= n; i++) {
        s->f8 = s->f8 << 1;
        s->f8 = s->f8 | 1;
    }
}
