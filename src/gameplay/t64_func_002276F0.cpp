#include "common.h"
struct S { char pad[8]; s32 mode; char pad2[4]; f32 len; };
extern "C" f32 func_0067B4D0(f32 x, f32 y);
extern "C" f32 func_002276F0(S* s, f32 x) {
    f32 v = s->len;
    switch (s->mode) {
    case 0:
        if (x > 0.0f) return func_0067B4D0(x, v);
        return v + func_0067B4D0(x, v);
    case 1:
        if (x > v) return v;
        if (x < 0.0f) return 0.0f;
        return x;
    case 2:
        break;
    }
    return 0.0f;
}
