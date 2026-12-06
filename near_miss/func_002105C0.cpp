// near miss: 47/59, sqrt.s and h->p load scheduling, float register numbering
#include "common.h"
extern "C" f32 sqrtf(f32);
struct A { char pad[0x44]; f32 f44; };
struct N { f32 x, y, z; char pad[0x20 - 0xC]; f32 f20; };
struct P { char pad[0xC]; f32 d; f32 x, y, z; };
struct H { char pad[0x10]; P* p; };
extern "C" f32 func_002105C0(A* a, f32* out, N* n, H* h, f32* tgt) {
    f32 x = n->x, y = n->y, z = n->z;
    f32 len = sqrtf(x * x + y * y + z * z);
    P* p = h->p;
    f32 d = (x * p->x + y * p->y + z * p->z) / len;
    f32 t = p->d - a->f44 / -d / len;
    t = (t < 1.0f) ? t : 1.0f;
    f32 f = (0.0f > t) ? 0.0f : t;
    f32 w = 1.0f - f;
    out[0] = w * out[0] + f * tgt[0];
    out[1] = w * out[1] + f * tgt[1];
    out[2] = w * out[2] + f * tgt[2];
    out[3] = w * out[3] + f * tgt[3];
    return n->f20 * f;
}
