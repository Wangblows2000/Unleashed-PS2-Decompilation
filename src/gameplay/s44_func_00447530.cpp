#include "common.h"
struct S44E { char pad[0x20]; f32 v20; f32 pad24; f32 v28; };
extern "C" s32 func_00447530(S44E* self, s32 sel, f32 delta, f32 limit) {
    f32* p = sel == 0 ? &self->v20 : &self->v28;
    if (delta < 0.0f) {
        f32 f = *p;
        if (f <= limit) return 1;
        f = f + delta;
        *p = f;
        if (f <= limit) { *p = limit; return 1; }
        return 0;
    } else {
        f32 f = *p;
        if (f >= limit) return 1;
        f = f + delta;
        *p = f;
        if (f >= limit) { *p = limit; return 1; }
        return 0;
    }
}
