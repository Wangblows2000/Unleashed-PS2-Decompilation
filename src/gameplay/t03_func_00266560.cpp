#include "common.h"
struct V3 { f32 x, y, z; };
struct M { V3 a, b, c; M(const M& o); };
extern "C" M* func_00266560(M* d, M s) {
    d->a = s.a;
    d->b = s.b;
    d->c = s.c;
    return d;
}
