#include "common.h"
struct S { char p[0x27C]; f32 a[1]; };
extern "C" f32 func_001EE390(S* s, int i) {
    if (i == 0) return s->a[i + 1];
    return s->a[i + 1] - s->a[i];
}
