#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct E { char* obj; s32 x4; char p8[8]; C_0084A2C0 v; };
struct S { char p0[4]; f32 f4; char p8[8]; s32 n; char p14[8]; f32 t; s32 cur; char p24[0xC]; E e[16]; };
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" s32 func_002FA060(const C_0084A2C0&);
extern "C" s32 func_002F9C60(S*, s32, s32);
extern "C" C_0084A2C0 func_002FA090(const C_0084A2C0&, s32, f32);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" s32 func_00680488();
static inline s32 wrap(s32 x) {
    u16 u = x;
    if (u & 0x8000) return u - 0x10000;
    return u;
}
extern "C" void func_002F9CE0(S* s, const C_0084A2C0& tgt, f32 dt) {
    s->t -= dt;
    if (!(s->t <= 0.0f)) return;
    if (s->n > 1) {
        for (int i = 0; i < 16; i++) {
            s32 k = (s->cur + 1) % 16;
            s->cur = k;
            if (!s->e[k].obj) continue;
            E* e = &s->e[k];
            s32 a = func_002FA060(func_000ED2F0(*(C_0084A2C0*)(e->obj + 0x520), tgt));
            s32 c = func_002F9C60(s, s->cur, a);
            s32 lim = 0xF800 / s->n;
            if (lim > 0x4000) lim = 0x4000;
            u16 u = a - c;
            s32 d;
            if (u & 0x8000) {
                d = u - 0x10000;
                if (-lim < d) d = -lim;
            } else {
                d = u;
                if (d < lim) d = lim;
            }
            s32 w = (u16)(c + d);
            if (w & 0x8000) w -= 0x10000;
            e->x4 = w;
            func_000DB420(&e->v, func_002FA090(tgt, e->x4, s->f4));
            break;
        }
    } else {
        if (s->n == 1) {
            for (int i = 0; i < 16; i++) {
                if (!s->e[i].obj) continue;
                E* e = &s->e[i];
                s->cur = i;
                s32 a = func_002FA060(func_000ED2F0(*(C_0084A2C0*)(e->obj + 0x520), tgt));
                e->x4 = a;
                func_000DB420(&e->v, func_002FA090(tgt, a, s->f4));
                break;
            }
        }
    }
    s->t = 12.0f + 30.0f * (4.656613e-10f * (f32)func_00680488());
}
