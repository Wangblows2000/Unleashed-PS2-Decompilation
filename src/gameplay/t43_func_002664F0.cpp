#include "common.h"
struct V3 { f32 x, y, z; };
struct S { s32 a; V3 p, q; f32 e, f; V3 r; };
extern "C" S* func_002664F0(S* d, S* s) {
    *d = *s;
    return d;
}
