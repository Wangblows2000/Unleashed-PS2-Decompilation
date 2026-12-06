#include "common.h"
struct CVector_GAIA_2ND;
extern "C" void func_001F94C0(CVector_GAIA_2ND*);
extern "C" void func_001F9760(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    virtual ~CVector_GAIA_2ND() {}
};
extern "C" void* func_0067ECC8(void*, int, unsigned int);
struct M_009910B0 { u8 b[0x40]; };
struct Off_009910B0 { f32 x, y; };
struct S1040_009910B0 {
    char p0[0xC];
    f32 f104C;
    char p1[0x2B4 - 0x10];
    s32 idx[(0x320 - 0x2B4) / 4];
    Off_009910B0 off[1];
};
struct O_009910B0 {
    char p0[0x9E0];
    f32 f9E0; f32 f9E4; f32 f9E8;
    char p1[0xA00 - 0x9EC];
    CVector_GAIA_2ND vA00;
    char p2[0x1040 - 0xA10];
    S1040_009910B0 s;
};
struct T { char p0[0x5C]; O_009910B0* o; char p1[0x68 - 0x60]; s32 u68; char p2[0x78 - 0x6C]; s32 h78; };
struct P_009910B0 {
    char p0[0x10];
    CVector_GAIA_2ND v10, v20, v30;
    char p40[0x48 - 0x40];
    s32 u48;
    f32 f4C;
    s32 u50;
    s32 u54;
    char p58[0x60 - 0x58];
};
extern "C" void* func_000D6BD0(unsigned int);
struct CC_009997C0 {
    char pad[0xF00];
    CC_009997C0(O_009910B0*, P_009910B0*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0290[];
static inline void* FxMgr() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            __register_global_object(D_009A02A0, (void*)func_002AF400, D_009A0290);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
    return D_00873234;
}
extern "C" u32 D_0099D250[];
extern "C" u8 D_0099D254[];
extern "C" f32 D_0099D25C[];
extern "C" char D_007C2DD0[];
extern "C" s32 D_00872FCC;
extern "C" s32 func_002C5D30(u32 id, const void* a, s32 b, s32 c, f32 d);
extern "C" s32 func_002C5C30(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_00985A60(O_009910B0*, CVector_GAIA_2ND*, f32);
extern "C" void func_002AFC50(void*, s32);
extern "C" void func_00990CB0(T*, M_009910B0*, const CVector_GAIA_2ND&);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" void Vec3_Normalize(CVector_GAIA_2ND*);
extern "C" void func_001F94D0(CVector_GAIA_2ND*, f32);
extern "C" f32 func_001F93A0(CVector_GAIA_2ND*);
extern "C" CVector_GAIA_2ND func_001F9D00(const M_009910B0*);
extern "C" CVector_GAIA_2ND func_001F93C0(const CVector_GAIA_2ND*);
extern "C" CVector_GAIA_2ND func_009853F0(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
static inline s32 sndAt(u8 flag, const void* pos) {
    u32 id = D_0099D250[0];
    if (flag) return func_002C5D30(id, pos, 0, 0, 500.0f);
    return func_002C5C30(id, 0, 0, 0);
}
static inline s32 snd(O_009910B0* o, f32 sc) {
    u8 flag = D_0099D254[0];
    if (flag) {
        CVector_GAIA_2ND v;
        func_00985A60(o, &v, sc * D_0099D25C[0]);
        return sndAt(flag, &v);
    }
    return sndAt(flag, D_007C2DD0);
}
extern "C" void func_009910B0(T* t) {
    snd(t->o, 1.0f);
    if (t->h78 != -1) {
        func_002AFC50(FxMgr(), t->h78);
        t->h78 = -1;
    }
    M_009910B0 m;
    CVector_GAIA_2ND off(0.0f, -30.0f, 0.0f);
    func_00990CB0(t, &m, off);
    u32 i = t->u68;
    if (i >= 8) i = 7;
    CVector_GAIA_2ND a(t->o->vA00);
    CVector_GAIA_2ND b(t->o->f9E0, a.y, t->o->f9E8);
    func_001F92F0(&b, a);
    Vec3_Normalize(&b);
    func_001F94D0(&b, t->o->s.f104C);
    func_001F92E0(&b, &a);
    S1040_009910B0* s = &t->o->s;
    Off_009910B0* q = &s->off[s->idx[i]];
    b.x += q->x;
    b.y += q->y;
    func_001F92F0(&b, func_001F9D00(&m));
    f32 sc = *(f32*)((char*)t->o + 0x1350);
    P_009910B0 p;
    func_0067ECC8(&p, 0, sizeof(p));
    p.f4C = (10.0f + func_001F93A0(&b)) / sc;
    func_009853F0(p.v10, func_001F9D00(&m));
    func_009853F0(p.v20, b);
    func_009853F0(p.v20, func_001F93C0(&p.v20));
    func_001F94D0(&p.v20, sc);
    p.u54 = 1;
    p.u50 = t->u68;
    p.u48 = D_00872FCC;
    new CC_009997C0(t->o, &p);
    t->u68++;
}
