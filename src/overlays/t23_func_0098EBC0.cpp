#include "common.h"
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_0098B680_0098C4C0 {
    char pad[0xC];
    CO_0098B680_0098C4C0(const char* s);
    ~CO_0098B680_0098C4C0();
};
struct Tab {
    s32 a[3]; s32 b[3];
    Tab() { char* q = (char*)this; int n = 0x18; if (q) { do { *q++ = 0; } while (--n); } }
};
struct Pr { s32 a; s32 b; };
struct S { u8 p0[0x994]; s32 u994; u8 p1[0xC08 - 0x998]; Pr pr[3]; u8 p2[0xF94 - 0xC20]; u8 uF94[4]; };
extern "C" const char* D_0099AD50[];
extern "C" const char* D_0099AD60[];
extern "C" const char* D_0099AD78[];
extern "C" s32 func_00680488();
extern "C" SP func_001620C0(void*, const CO_0098B680_0098C4C0&, f32);
static inline void play(S* s, const char* n) {
    CO_0098B680_0098C4C0 c(n);
    func_001620C0(s->uF94, c, 0.0f);
}
extern "C" void func_0098EBC0(S* s) {
    Tab t;
    t.a[0] = s->pr[0].a;
    t.a[1] = s->pr[1].a;
    t.a[2] = s->pr[2].a;
    t.b[0] = s->pr[0].b;
    t.b[1] = s->pr[1].b;
    t.b[2] = s->pr[2].b;
    s32 lo = t.a[s->u994];
    s32 hi = t.b[s->u994];
    s32 r = func_00680488() % 101;
    if (r <= lo) {
        play(s, D_0099AD50[0]);
    } else if (r <= hi) {
        play(s, D_0099AD60[0]);
    } else {
        play(s, D_0099AD78[0]);
    }
}
