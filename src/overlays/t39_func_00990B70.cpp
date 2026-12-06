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
struct CVector_DRAGOON { f32 x, y, z; virtual ~CVector_DRAGOON() {} };
struct A {
    u8 unk0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(f32 t, s32 a, s32 b, s32 c);
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
    u8 p0[0x520 - 0x20]; u8 u520[0x594 - 0x520]; u8* u594; u8 p1[0x9A4 - 0x598]; f32 f9A4;
    u8 p2b[4]; f32 f9AC; u8 p2c[0x9D0 - 0x9B0]; u8 u9D0[0xBA0 - 0x9D0]; u8 uBA0[0xD0C - 0xBA0];
    f32 fD0C; f32 fD10; u8 pD14[0xD1C - 0xD14]; f32 fD1C; f32 fD20; f32 fD24; f32 fD28;
    u8 pD2C[0xF00 - 0xD2C]; u8 uF00[0x18]; f32 fF18; u8 pF1C[0xF38 - 0xF1C]; s32 wF38;
    u8 p5[0xF94 - 0xF3C]; u8 uF94[0x1040 - 0xF94]; u8 u1040[4];
};
struct T { u8 p0[0x5C]; u32 w5C; f32 f60; s32 w64; u32 w68; u32 w6C; f32 f70; };
extern "C" const char* const D_0099ACE8[];
extern "C" s32 D_0099AE1C[];
extern "C" char D_0099AE30[];
extern void* D_00873260;
extern "C" A* func_00164070(T* s);
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_001640A0(T*);
extern "C" void func_0098EAA0(A*, s32, s32);
extern "C" SP func_001620C0(void*, const CO_0098B680_0098C4C0&, f32);
extern "C" void func_002C1A00(void*, s32, s32);
extern "C" void func_0039C9E0(void*, s32, s32, s32, f32);
extern "C" void func_00985B40(A*, s32, const char*, s32, f32, f32, f32, f32, f32, f32);
extern "C" void func_00989590(A*, s32, s32, s32, void*);
extern "C" void func_00987610(A*, s32, s32);
extern "C" CVector_DRAGOON func_009858E0(const void*, const void*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" void func_0098AF80(A*);
extern "C" void func_0098B050(A*);
static inline void play(A* s, const char* n) {
    CO_0098B680_0098C4C0 c(n);
    func_001620C0(s->uF94, c, 0.0f);
}
static inline bool done(u8* m) {
    f32 t = *(f32*)(m + 0x110);
    return func_0039C0D0(m) - 1.0f <= t;
}
static inline void norm(f32& a) {
    a += 360.0f * (a < 0.0f) - 360.0f * (360.0f < a);
}
static inline void approach(f32& v, f32 tgt, f32 step) {
    if (tgt < v) {
        v -= step;
        if (v <= tgt) v = tgt;
    } else {
        v += step;
        if (tgt <= v) v = tgt;
    }
}
extern "C" void BossEggDragoon_CState_Electric_vfunc05_DRAGOON(T* t) {
    A* u = func_00164070(t);
    t->f60 += func_001640A0(t);
    switch (t->w5C) {
    case 0:
        u->v26(0.2f, 0x1B, 0, 0);
        func_0039C9E0(u->u9D0, 2, 0, 0, 0.2f);
        t->w5C++;
        break;
    case 1: {
        bool b = done(u->u594);
        if (b) {
            func_00985B40(u, 0xB8, D_0099AE30, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            func_00989590(u, 0x524AE, 3, 3, u->uF00);
            t->w5C++;
        }
        break;
    }
    case 2:
        u->v26(0.2f, 0x1C, 1, 0);
        func_0039C9E0(u->u9D0, 3, 1, 0, 0.2f);
        func_00987610(u, 1, 1);
        t->w5C++;
    case 3: {
        CVector_DRAGOON d1 = func_009858E0(u->uBA0, u->u1040);
        f32 a1 = 57.29578f * func_0067B4B8(d1.z, -d1.x);
        norm(a1);
        CVector_DRAGOON d2 = func_009858E0(u->uBA0, u->u520);
        f32 a2 = 57.29578f * func_0067B4B8(d2.z, -d2.x);
        norm(a2);
        if (a1 - a2 > 180.0f) a1 -= 360.0f;
        else if (a1 - a2 < -180.0f) a2 -= 360.0f;
        if (a1 - a2 < -u->fD0C) u->f9A4 -= u->fD10;
        else if (u->fD0C < a1 - a2) u->f9A4 += u->fD10;
        else t->w5C++;
        break;
    }
    case 4:
        u->v26(0.2f, D_0099AE1C[t->w64], 0, 0);
        func_0039C9E0(u->u9D0, 4, 0, 0, 0.2f);
        func_00989590(u, 0x624AE, 1, -1, 0);
        t->w68 = 10000;
        t->w6C = 10000;
        t->w5C++;
        break;
    case 5: {
        f32 f = u->v32();
        if (t->w68) {
            u32 tab[4] = {30, 35, 30, 35};
            t->w68 = tab[t->w64 - 1];
            if (f >= (f32)t->w68) {
                func_0098AF80(u);
                t->w68 = 0;
            }
        }
        if (t->w6C) {
            u32 tab2[4] = {60, 60, 60, 60};
            t->w6C = tab2[t->w64 - 1];
            if (f >= (f32)t->w6C) {
                func_0098B050(u);
                t->w6C = 0;
            }
        }
        bool b = done(u->u594);
        if (b) {
            if (--t->w64 > 1) {
                t->w5C = 2;
            } else if (t->w64 == 1) {
                t->w5C = 4;
            } else {
                func_00987610(u, 0, 0);
                u->v26(0.2f, 0x16, 0, 0);
                func_0039C9E0(u->u9D0, 0, 0, 0, 0.2f);
                if (u->wF38) func_002C1A00(D_00873260, 5, 5);
                t->w5C++;
            }
        }
        break;
    }
    case 6: {
        bool b = done(u->u594);
        if (b) play(u, D_0099ACE8[0]);
        break;
    }
    }
    if (t->w5C == 6) {
        approach(u->f9AC, 0.0f, u->fD20);
    } else if (t->f70 < t->f60) {
        approach(u->f9AC, u->fD1C, u->fD20);
    }
    if (t->w5C >= 4) {
        approach(u->fF18, u->fD28, -u->fD24);
    }
    func_0098EAA0(u, 1, 0);
}
