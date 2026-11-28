#include "common.h"
struct E32 { char pad[0x18]; f32 w; char pad2[0x30 - 0x1C]; };
struct O32 { char pad[0x10]; u32 n; E32* arr; };
extern "C" f32 func_0034D140(void*);
extern "C" f32 func_0034C7C0(O32* self) {
    f32 best = 0.0f;
    for (u32 i = 0; i < self->n; i++) {
        E32* e = &self->arr[i];
        f32 v = e->w * func_0034D140(e);
        if (best < v) best = v;
    }
    return best;
}
