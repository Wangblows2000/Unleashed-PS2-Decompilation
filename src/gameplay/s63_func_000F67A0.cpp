#include "common.h"
struct V3 { f32 x, y, z; };
struct S { char p[0x190]; f32 f[9]; };
extern "C" void func_000F67A0(S* s, V3* a, V3* b, V3* c, f32 k) {
    V3 la = *a;
    V3 lb = *b;
    V3 lc = *c;
    s->f[0] += la.x * k; s->f[1] += la.y * k; s->f[2] += la.z * k;
    s->f[3] += lb.x * k; s->f[4] += lb.y * k; s->f[5] += lb.z * k;
    s->f[6] += lc.x * k; s->f[7] += lc.y * k; s->f[8] += lc.z * k;
}
