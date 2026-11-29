#include "common.h"
struct O { char pad[0xB08]; f32 b; f32 c; char pad2[0xB1C - 0xB10]; f32 a; };
extern "C" f32 func_003B4AD0(O* o) {
    f32 a = o->a;
    f32 c = o->c;
    f32 b = o->b;
    if (a < 0.0f) return 0.0f;
    if (b < 0.0f) b = 0.0f;
    f32 r = a - b;
    if (!(c <= r)) c = r;
    if (c < 0.0f) c = 0.0f;
    b = b - c;
    if (b < 0.0f) b = 0.0f;
    f32 q = b / a;
    if (q < 0.0f) q = 0.0f;
    return q;
}
