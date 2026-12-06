#include "common.h"
struct T_0051DA10 {
    f32 t[3];
    f32 pad0C;
    f32 q[4];
    f32 s[3];
    f32 pad2C;
};
extern "C" void func_00517580(f32* out, const f32* a, const f32* b, f32 t);
extern "C" void func_0051DA10(T_0051DA10* out, const T_0051DA10* a, const T_0051DA10* b, s32 n, f32 t) {
    for (s32 i = 0; i < n; i++) {
        out->t[0] = a->t[0] + t * (b->t[0] - a->t[0]);
        out->t[1] = a->t[1] + t * (b->t[1] - a->t[1]);
        out->t[2] = a->t[2] + t * (b->t[2] - a->t[2]);
        out->s[0] = a->s[0] + t * (b->s[0] - a->s[0]);
        out->s[1] = a->s[1] + t * (b->s[1] - a->s[1]);
        out->s[2] = a->s[2] + t * (b->s[2] - a->s[2]);
        func_00517580(out->q, a->q, b->q, t);
        out++;
        a++;
        b++;
    }
}
