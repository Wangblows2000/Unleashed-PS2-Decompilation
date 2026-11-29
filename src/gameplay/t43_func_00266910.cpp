#include "common.h"
struct V3 { f32 x, y, z; };
struct S { V3 p, q, r; f32 e; u8 f; f32 g; };
extern "C" S* func_00266910(S* d, S* s) {
    *d = *s;
    return d;
}
