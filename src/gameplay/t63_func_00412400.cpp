#include "common.h"
extern "C" f32 fabsf(f32 x);
extern "C" f32 func_00412610(void* s);
struct S { char pad[0x219]; u8 f219; u8 f21A; u8 f21B; };
extern "C" f32 func_00412400(S* s, f32 x, f32 y) {
    if (fabsf(x) < 0.01f) return 0.0f;
    int a;
    if (!s->f21B) a = 1; else a = 0;
    if (x > 0.0f) a ^= 1;
    if (a) {
        f32 r = func_00412610(s) * y;
        s->f219 = 1;
        return r;
    }
    f32 r = func_00412610(s) * y;
    s->f219 = 2;
    return -r;
}
