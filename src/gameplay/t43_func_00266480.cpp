#include "common.h"
struct V3 { f32 x, y, z; };
struct S { s32 a, b, c; V3 p, q, r; };
extern "C" S* func_00266480(S* d, S* s) {
    *d = *s;
    return d;
}
