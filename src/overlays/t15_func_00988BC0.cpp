#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct Q { u8 b[16]; };
struct CC_00998740 { CVector_MORAY a; CVector_MORAY b; void* w20; s32 w24; f32 f28; u8 p2C[4]; CC_00998740(); };
struct CC_002F3800 { s32 w; CC_002F3800(void*, s32); };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_009987B0 {
    u8 pad[0x6A0];
    CC_009987B0(CC_00998740*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct P { u8 p0[0x110]; f32 f110; };
struct G { u8 p0[0xC8]; f32 fC8; };
class UnkVirt_00988BC0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(s32, f32, s32, s32); virtual void v27(); virtual s32 v28();
};
class S : public UnkVirt_00988BC0 {
public:
    u8 p20[0x4D0 - 0x20]; M m4D0; u8 p510[0x594 - 0x510]; P* p594; u8 p598[0xA58 - 0x598];
    f32 fA58; u8 pA5C[4]; s32 wA60; u8 pA64[8]; f32 fA6C; u8 pA70[8]; s32 wA78; u8 pA7C[8]; s32 wA84;
    u8 pA88[0xBEC - 0xA88]; s32 wBEC; u8 pBF0[0xCEC - 0xBF0]; u8 uCEC[0x18]; CC_009987B0* pD04;
    u8 pD08[0x10BC - 0xD08]; s32 w10BC;
};
extern "C" void* D_00872F94;
extern "C" s32 D_009A3720[];
extern "C" char D_009A3A68[];
extern "C" void func_001FA490(void*, const void*);
extern "C" s32 func_00681890(s32, const char*);
extern "C" s32 func_0039CCF0(void*, s32, M*, M*);
extern "C" void func_001F9FE0(M*, s32);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" s32 func_002F37E0(void*);
extern "C" G* func_002EFB60();
extern "C" CVector_MORAY func_001F9D00(const M*);
extern "C" CVector_MORAY func_001F9C90(const M*);
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" void* func_001FE690(Q*);
extern "C" void* Bitset128_ConstructWithBit(Q*, s32);
extern "C" void* func_001FEF90(void*, void*, void*);
static inline void* mk() {
    Q qa;
    void* x = func_001FE690(&qa);
    Q qb;
    return func_001FEF90(D_00872F94, x, Bitset128_ConstructWithBit(&qb, 0x10));
}
extern "C" s32 func_0098D780(S*, s32, s32, s32);
extern "C" void func_00988BC0(S* s) {
    if (s->p594->f110 >= 3.0f) {
        s->wA78 = 1;
        s->fA6C = 3600.0f;
    }
    if (s->v28() == 0) return;
    s->v26(7, 1.0f, 1, 0);
    s->wA84 = 0;
    s->wA60 = 0;
    s->wA78 = 1;
    s->fA58 = 3600.0f;
    s->fA6C = 3600.0f;
    s->wBEC = 4;
    if (s->pD04 == 0) {
        M m;
        s32 k;
        if (s->p594 == 0 || func_00681890(k = D_009A3720[0], D_009A3A68) == 0 || func_0039CCF0(s->p594, k, &m, &s->m4D0) == 0) {
            func_001FA490(&m, &s->m4D0);
        }
        func_001F9FE0(&m, -0x11C7);
        CC_00998740 p;
        func_0067ECC8(&p, 0, 0x30);
        CC_002F3800 h(s->uCEC, 0);
        p.w24 = func_002F37E0(s->uCEC);
        p.f28 = func_002EFB60()->fC8;
        func_00984220(&p.a, &func_001F9D00(&m));
        func_00984220(&p.b, &func_001F9C90(&m));
        p.w20 = mk();
        s->pD04 = new CC_009987B0(&p);
        s->w10BC = func_0098D780(s, 0x51FAE, 0, -1);
    }
}
