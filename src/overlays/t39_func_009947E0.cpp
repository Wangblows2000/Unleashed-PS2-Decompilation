#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_DRAGOON {
    f32 x, y, z;
    CVector_DRAGOON() { func_001F94C0(this); }
    CVector_DRAGOON(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_DRAGOON() {}
};
typedef CVector_DRAGOON V;
struct M { u8 b[0x40]; };
struct P18 {
    u8 p0[0x9A0]; f32 f9A0; u8 p9A4[0xD64 - 0x9A4];
    f32 fD64, fD68, fD6C, fD70, fD74, fD78, fD7C, fD80, fD84, fD88;
    u8 pD8C[0x1040 - 0xD8C]; V v1040;
};
struct U {
    V v0; u8 p10[8]; P18* p18; void* p1C; s32 w20; u8 p24[0xC]; V v30; V v40; u8 p50[0x20];
    f32 f70, f74; s32 w78; f32 f7C, f80, f84, f88; s32 w8C, w90;
};
extern "C" char D_0099B830[];
extern "C" char D_0099B838[];
extern "C" char D_0099B820[];
extern "C" void func_009859D0(P18*, void*, M*);
extern "C" V func_001F9D00(const M*);
extern "C" V func_00985890(void*, const V&);
extern "C" V func_009858E0(const V&, const V&);
extern "C" V func_009858F0(const V&, const V&);
extern "C" void Vec3_Normalize(void*);
extern "C" V func_0098AD90(const V&);
extern "C" void func_001F94D0(void*, f32);
extern "C" void func_001F92E0(void*, const V&);
extern "C" V func_00994FF0(P18*);
extern "C" s32 func_00680488();
extern "C" void func_00298CE0(void*, s32, V*, void*, V*, f32);
static inline f32 sg() { return (func_00680488() & 1) ? 1.0f : -1.0f; }
extern "C" void func_009947E0(U* u) {
    V* pos = &u->p18->v1040;
    V base(pos->x, 0.0f, pos->z);
    u->f88 = u->p18->f9A0;
    u->w90 = 1;
    V a;
    V b;
    V c;
    V d;
    V e;
    switch (u->w20) {
    case 0: {
        M m;
        func_009859D0(u->p18, D_0099B830, &m);
        func_00985890(&b, func_001F9D00(&m));
        func_00985890(&a, *pos);
        func_00985890(&c, func_009858E0(a, b));
        Vec3_Normalize(&c);
        d.y = 0.0f;
        func_00985890(&d, func_0098AD90(c));
        func_001F94D0(&d, u->p18->fD64);
        d.y = u->p18->fD68;
        e.y = 0.0f;
        func_00985890(&e, c);
        func_001F94D0(&e, u->p18->fD6C);
        e.y = u->p18->fD70;
        func_001F92E0(&b, d);
        func_001F92E0(&a, e);
        func_00985890(u, func_00994FF0(u->p18));
        break;
    }
    case 1: {
        M m;
        func_009859D0(u->p18, D_0099B838, &m);
        func_00985890(&a, func_001F9D00(&m));
        func_00985890(&b, func_00994FF0(u->p18));
        func_00985890(&c, func_009858E0(a, b));
        Vec3_Normalize(&c);
        func_00985890(&d, c);
        func_001F94D0(&d, u->p18->fD74);
        d.y = u->p18->fD78;
        e.y = 0.0f;
        func_00985890(&e, func_0098AD90(c));
        func_001F94D0(&e, u->p18->fD7C);
        e.y = u->p18->fD80;
        func_001F92E0(&b, d);
        func_001F92E0(&a, e);
        func_00985890(u, func_00994FF0(u->p18));
        break;
    }
    case 2: {
        M m;
        func_009859D0(u->p18, D_0099B830, &m);
        b.y = pos->y;
        b.z = 0.0f;
        b.x = 0.0f;
        func_00985890(&a, b);
        func_00985890(&c, func_009858E0(func_001F9D00(&m), b));
        Vec3_Normalize(&c);
        e.y = 0.0f;
        func_00985890(&e, func_0098AD90(c));
        func_001F94D0(&e, u->p18->fD84);
        e.y = u->p18->fD88;
        func_001F92E0(&a, e);
        func_00985890(u, b);
        break;
    }
    }
    if (0.0f < u->f7C) {
        u->f7C -= u->f88;
        f32 k = u->f84 * (u->f7C / u->f80);
        b.x += k * sg();
        b.y += k * sg();
        b.z += k * sg();
        a.x += k * sg();
        a.y += k * sg();
        a.z += k * sg();
    }
    if (u->w8C) {
        if (u->f70 < 1.0f) {
            V w = func_009858E0(a, u->v40);
            func_001F94D0(&w, u->f70);
            func_00985890(&u->v40, func_009858F0(u->v40, w));
            func_00985890(&w, func_009858E0(b, u->v30));
            func_001F94D0(&w, u->f70);
            func_00985890(&u->v30, func_009858F0(u->v30, w));
            u->f70 += u->f74;
        } else {
            u->w8C = 0;
            u->f70 = 0.0f;
            func_00985890(&u->v40, a);
            func_00985890(&u->v30, b);
        }
    } else {
        func_00985890(&u->v40, a);
        func_00985890(&u->v30, b);
    }
    func_00298CE0(u->p1C, u->w78, &u->v40, D_0099B820, &u->v30, -1.0f);
}
