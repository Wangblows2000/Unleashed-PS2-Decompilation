#include "common.h"
struct D5C { char pad[0x424]; s32 a424; s32 a428; s32 a42c; f32 a430; f32 a434; char pad2[0x44]; s32 a47c; };
struct E { char pad[0x5C]; D5C* p; };
struct O { char pad0[0xC]; E** arr; u32 n; char pad1[0x20]; s32 i34; char pad2[0x0C]; f32 f44; };
extern "C" s32 func_0048E7E0(O* o);
extern "C" void func_0048DD20(O* self, s32 unused, f32* v) {
    if (self->f44 == 0.0f) {
        u32 i = 0;
        for (; i < self->n; i++) {
            f32 y = v[1];
            D5C* p = self->arr[i]->p;
            f32 x = v[0];
            if (p) {
                p->a424 = 0;
                p->a428 = 1;
                p->a42c = 0;
                p->a430 = x;
                p->a434 = y;
                p->a47c = 1;
            }
        }
    } else {
        if (func_0048E7E0(self) == 0) self->i34 = -1;
    }
}
