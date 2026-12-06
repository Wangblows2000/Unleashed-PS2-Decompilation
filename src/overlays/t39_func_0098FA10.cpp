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
    u8 p0[0x594 - 0x20]; u8* u594; u8 p1[0x998 - 0x598]; s32 u998; u8 p2[0x9AC - 0x99C]; f32 u9AC;
    u8 p2b[0x9D0 - 0x9B0]; u8 u9D0[4];
    u8 p3[0xBA4 - 0x9D4]; f32 uBA4; u8 p3b[0xC30 - 0xBA8]; f32 uC30; u8 p3c[4]; f32 uC38; f32 uC3C; u8 p3d[4]; f32 uC44;
    u8 p4[0xF00 - 0xC48]; u8 uF00[0x94]; u8 uF94[4]; u8 p5[0x1044 - 0xF98]; f32 u1044;
};
struct T { u8 p0[0x5C]; u32 w5C; f32 f60; };
extern "C" const char* const D_0099AD40[];
extern "C" u8 D_007C2DD0[];
extern "C" A* func_00164070(T* s);
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_001640A0(T*);
extern "C" void func_0098EAA0(A*, s32, s32);
extern "C" SP func_001620C0(void*, const CO_0098B680_0098C4C0&, f32);
extern "C" void func_0039C9E0(void*, s32, s32, s32, f32);
extern "C" void func_00994690(s32, s32, f32);
extern "C" void func_00989590(A*, s32, s32, s32, void*);
extern "C" void func_00989770(A*, s32);
extern "C" void func_009872A0(A*);
extern "C" void func_00985900(A*, void*);
static inline void play(A* s, const char* n) {
    CO_0098B680_0098C4C0 c(n);
    func_001620C0(s->uF94, c, 0.0f);
}
static inline bool done(u8* m) {
    f32 t = *(f32*)(m + 0x110);
    return func_0039C0D0(m) - 1.0f <= t;
}
extern "C" void BossEggDragoon_CState_DrillCrush_vfunc05_DRAGOON(T* t) {
    A* u = func_00164070(t);
    t->f60 += func_001640A0(t);
    switch (t->w5C) {
    case 0:
        u->v26(0.2f, 0x19, 0, 0);
        func_0039C9E0(u->u9D0, 2, 0, 0, 0.2f);
        func_00994690(u->u998, 1, 0.0f);
        t->w5C++;
    case 1: {
        bool b = done(u->u594);
        if (b) {
            u->v26(0.2f, 0x18, 1, 0);
            func_0039C9E0(u->u9D0, 3, 1, 0, 0.2f);
            func_00989590(u, 0x1E24AE, 3, 5, u->uF00);
            t->w5C++;
        }
        break;
    }
    case 2:
        if (u->uC38 < t->f60) {
            func_00989770(u, 5);
            u->v26(0.2f, 0x1A, 0, 0);
            func_0039C9E0(u->u9D0, 1, 0, 0, 0.2f);
            t->f60 = 0.0f;
            t->w5C++;
        }
        break;
    case 3:
        if (u->uC3C < t->f60) {
            func_009872A0(u);
            t->w5C++;
        }
        break;
    case 4: {
        bool b = done(u->u594);
        if (b) {
            u->v26(0.2f, 0x17, 0, 0);
            func_0039C9E0(u->u9D0, 0, 0, 0, 0.2f);
            t->w5C++;
        }
        break;
    }
    case 5:
        if (u->u1044 < u->uBA4 + u->uC30) {
            play(u, D_0099AD40[0]);
        }
        break;
    }
    func_00985900(u, D_007C2DD0);
    u->u9AC += u->uC44;
    if (u->u9AC < 0.0f) u->u9AC = 0.0f;
    func_0098EAA0(u, 0, 1);
}
