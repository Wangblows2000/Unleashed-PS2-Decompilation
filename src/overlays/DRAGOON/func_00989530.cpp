#include "common.h"
struct T { f32 x; f32 y; f32 z; f32 w; };
extern "C" T* func_00989530(T* s, f32 x, f32 y, f32 z, f32 w) {
    s->x = x;
    s->y = y;
    s->z = z;
    s->w = w;
    return s;
}
