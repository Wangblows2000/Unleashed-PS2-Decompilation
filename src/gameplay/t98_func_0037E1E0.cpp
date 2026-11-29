#include "common.h"
struct E { f32 f0; f32 f4; char pad8[0x18]; f32 x, y, z; char pad2C[4]; };
struct X { char pad[0xF0]; E* pF0; };
struct S {
    char pad0[0x594]; X* p594; char pad598[0x464]; f32 f9FC; char padA00[0x24]; s32 xA24;
    char padA28[0xD8]; f32 fB00; char padB04[0xD0]; f32 fBD4; char padBD8[8]; f32 fBE0, fBE4, fBE8;
};
extern "C" char D_007ECE18[];
extern "C" s32 func_0039CCA0(X*, const char*);
extern "C" s32 func_00278A50(S*);
extern "C" void func_0037E1E0(S* s) {
    X* x = s->p594;
    if (!x) return;
    E* arr = x->pF0;
    if (!arr) return;
    E* e = &arr[func_0039CCA0(x, D_007ECE18)];
    f32* c = &e->x;
    f32 a = s->f9FC;
    f32 d = a - (a - s->fB00);
    if (func_00278A50(s)) {
        f32 k = 0.3f * d;
        s->fBE0 = c[0] + k;
        s->fBE4 = c[1] + k;
        s->fBE8 = c[2] + k;
        s->fBD4 = e->f4 + 0.035f * d;
    } else if (s->xA24 == 0) {
        { f32 m = c[0]; f32 t = s->fBE0 - 0.1f; s->fBE0 = t; if (t < m) s->fBE0 = m; }
        { f32 m = c[1]; f32 t = s->fBE4 - 0.1f; s->fBE4 = t; if (t < m) s->fBE4 = m; }
        { f32 m = c[2]; f32 t = s->fBE8 - 0.1f; s->fBE8 = t; if (t < m) s->fBE8 = m; }
        { f32 m = e->f4; f32 t = s->fBD4 - 0.1f; s->fBD4 = t; if (t < m) s->fBD4 = m; }
    }
    c[0] = s->fBE0;
    c[1] = s->fBE4;
    c[2] = s->fBE8;
    e->f4 = s->fBD4;
}
