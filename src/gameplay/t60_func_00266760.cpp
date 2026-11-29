#include "common.h"
struct V { f32 x, y, z; };
struct S60_266760 {
    int a, b, c; V v0, v1, v2; int d; V v3;
    S60_266760(const S60_266760& o);
};
S60_266760::S60_266760(const S60_266760& o)
    : a(o.a), b(o.b), c(o.c), v0(o.v0), v1(o.v1), v2(o.v2), d(o.d), v3(o.v3) {}
