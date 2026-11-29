#include "common.h"
struct S44D { void* p; char pad[0x70]; f32 v74; char pad2[0xA0 - 0x78]; f32 vA0; };
extern "C" f32 fabsf(f32);
extern "C" f32 func_00238390(void*);
extern "C" f32 func_00447330(S44D* self) {
    f32 f = func_00238390(self->p);
    f32 a, b, h;
    a = self->vA0;
    b = self->v74;
    h = f / 2.0f;
    f32 r = a - b;
    if (fabsf(r) > h) {
        if (b < h) {
            r = -(b + (f - a));
        } else {
            r = a + (f - b);
        }
    }
    return r;
}
