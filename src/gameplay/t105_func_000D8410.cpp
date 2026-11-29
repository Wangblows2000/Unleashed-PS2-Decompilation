#include "common.h"
struct Mtx { f32 m[15]; s32 flag; };
extern "C" void func_000D8410(Mtx* d, f32* s, s32 mode) {
    switch (mode) {
    case 0:
        d->flag = 1;
        d->m[0] = d->m[5] = d->m[10] = 1.0f;
        d->m[1] = d->m[2] = d->m[3] = 0.0f;
        d->m[4] = d->m[6] = d->m[7] = 0.0f;
        d->m[8] = d->m[9] = d->m[11] = 0.0f;
        d->m[12] = d->m[13] = d->m[14] = 0.0f;
        d->m[0] = s[0];
        d->m[5] = s[1];
        d->m[10] = s[2];
        break;
    case 2: {
        f32 f = s[0];
        d->m[0] *= f; d->m[1] *= f; d->m[2] *= f;
        f = s[1];
        d->m[4] *= f; d->m[5] *= f; d->m[6] *= f;
        f = s[2];
        d->m[8] *= f; d->m[9] *= f; d->m[10] *= f;
        break;
    }
    case 1:
        d->m[0] *= s[0]; d->m[1] *= s[1]; d->m[2] *= s[2];
        d->m[4] *= s[0]; d->m[5] *= s[1]; d->m[6] *= s[2];
        d->m[8] *= s[0]; d->m[9] *= s[1]; d->m[10] *= s[2];
        d->m[12] *= s[0]; d->m[13] *= s[1]; d->m[14] *= s[2];
        break;
    }
}
