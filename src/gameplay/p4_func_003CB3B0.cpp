#include "common.h"
struct S3CB3B0 { char pad[0xB8C]; u32 wB8C; char padB90[0xC2C - 0xB90]; f32 fC2C; };
extern "C" f32 D_00871DB0;
extern "C" f32 D_00871DB4;
extern "C" f32 D_00871D64;
static inline void sc(f32* v) { *v = *v * D_00871D64; }
extern "C" f32 func_003CB3B0(S3CB3B0* s) {
    f32 a = D_00871DB0;
    f32 b = D_00871DB4;
    sc(&a);
    sc(&b);
    f32 t = b + a * (f32)s->wB8C;
    return t * (s->fC2C / 100.0f);
}
