#include "common.h"
struct S44C { void* p; char pad[0x24]; f32 v28; char pad2[0x74 - 0x2C]; f32 v74; };
extern "C" f32 func_00238390(void*);
extern "C" void func_00447C80(S44C* self) {
    f32 f = func_00238390(self->p);
    self->v74 += self->v28;
    f32 t = self->v74;
    if (t >= f) {
        self->v74 = t - f;
    } else if (t <= 0.0f) {
        self->v74 = t + f;
    }
    self->v28 = 0.0f;
}
