#include "common.h"
struct E { char p[0xC]; f32 a; f32 x, y, z; f32 b; char q[0x10]; };
extern "C" void func_001FE1E0(void* u, E* e, int n, f32* v) {
    for (int i = n - 1; i >= 0; i--, e++) {
        f32 o = e->b;
        e->a = o;
        e->b = o * -(v[0] * e->x + v[1] * e->y + v[2] * e->z);
    }
}
