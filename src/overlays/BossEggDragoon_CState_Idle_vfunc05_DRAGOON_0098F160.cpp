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
struct A {
    u8 unk0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(f32 t, s32 a, s32 b, s32 c);
    u8 p0[0x594 - 0x20]; u8* u594; u8 p1[0x990 - 0x598]; s32 u990; u8 p2[0x9AC - 0x994]; f32 u9AC;
    u8 p3[0xBFC - 0x9B0]; f32 uBFC; u8 p4[0xF8C - 0xC00]; u32 uF8C; u8 p5[4]; u8 uF94[4];
};
struct T { u8 p0[0x5C]; f32 f5C; f32 f60; };
extern "C" const char* const D_0099AD08[];
extern "C" A* func_00164070(T* s);
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_001640A0(T*);
extern "C" void func_0098EAA0(A*, s32, s32);
extern "C" SP func_001620C0(void*, const CO_0098B680_0098C4C0&, f32);
static inline void play(A* s, const char* n) {
    CO_0098B680_0098C4C0 c(n);
    func_001620C0(s->uF94, c, 0.0f);
}
static inline void play2(A* s, const char* n) {
    s->u990 = (s->uF8C & 1) + 1;
    CO_0098B680_0098C4C0 c(n);
    func_001620C0(s->uF94, c, 0.0f);
}
static inline bool done(u8* m) {
    f32 t = *(f32*)(m + 0x110);
    return func_0039C0D0(m) - 1.0f <= t;
}
extern "C" void BossEggDragoon_CState_Idle_vfunc05_DRAGOON(T* t) {
    A* u = func_00164070(t);
    bool b = done(u->u594);
    if (b) {
        u->v26(0.2f, 0x27, 1, 0);
    }
    if (0.0f <= u->u9AC) {
        t->f5C += func_001640A0(t);
        if (t->f60 < t->f5C) {
            play2(u, D_0099AD08[0]);
        }
    }
    u->u9AC += u->uBFC;
    if (u->u9AC < 0.0f) u->u9AC = 0.0f;
    func_0098EAA0(u, 1, 1);
}
