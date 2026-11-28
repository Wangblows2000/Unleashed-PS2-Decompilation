#include "common.h"
struct Q { u8 b[0x40]; };
struct R { f32 f[0x1C]; };
struct A { s32 h[3]; u8 p0[4]; Q m[3]; u8 p1[0xDC - 0xD0]; s32 hDC[3]; };
struct O { u8 u0[0x4D0]; Q u4D0; u8 p[0x594 - 0x510]; s32 u594; };
extern "C" R* func_0039CD50(s32, s32);
extern "C" void func_0039CCB0(s32, s32, Q*, void*);
extern "C" void func_001FA490(Q*, Q*);
extern "C" void func_001FA0D0(Q*, f32, f32, f32);
extern "C" void func_0023B040(O*, s32, Q*);
struct R2 { u8 u0[0x70]; f32 x; f32 y; f32 z; };
extern "C" void func_00986CF0(O* s, A* a) {
    for (s32 i = 0; i < 3; i++) {
        R2* r = (R2*)func_0039CD50(s->u594, a->h[i]);
        func_0039CCB0(s->u594, a->h[i], &a->m[i], &s->u4D0);
        Q q;
        func_001FA490(&q, &a->m[i]);
        func_001FA0D0(&q, r->x, r->y, r->z);
        func_0023B040(s, a->hDC[i], &q);
    }
}
