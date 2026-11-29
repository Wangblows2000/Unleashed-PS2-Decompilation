#include "common.h"
struct S44F { char pad[0x1E0]; f32 x, y, z; };
extern "C" u8 D_007FAD80[];
extern "C" void func_003D7DF0(void* a, void* b, void* c, s32 d);
extern "C" void func_004485D0(S44F* self) {
    f32 m[16];
    func_003D7DF0((char*)self + 0x1A0, D_007FAD80, m, 0);
    self->x = 0.5f * m[0];
    self->y = 0.5f * m[5];
    self->z = 0.5f * m[10];
}
