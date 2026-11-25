#include "common.h"
extern "C" char D_0086E170[];
struct T { f32 x; f32 y; f32 z; void* vt; };
extern "C" T* func_00989500(T* s, f32 x, f32 y, f32 z) {
    s->vt = D_0086E170;
    s->x = x;
    s->y = y;
    s->z = z;
    return s;
}
