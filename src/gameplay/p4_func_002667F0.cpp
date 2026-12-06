#include "common.h"
struct V3 { f32 x, y, z; };
struct S { s32 a, b; V3 v0; V3 v1; s32 c, d; V3 v2; };
extern "C" S* func_002667F0(S* d, const S* s) {
    *d = *s;
    return d;
}
