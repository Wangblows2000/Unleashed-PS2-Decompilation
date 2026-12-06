#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct Q { u8 b[16]; };
struct CC_00993200 { CVector_MORAY a; CVector_MORAY b; void* w20; s32 w24; f32 f28; f32 f2C; f32 f30; u8 p34[0xC]; CC_00993200(); };
struct CC_002F3800 { s32 w; CC_002F3800(void*, s32); };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_00993270 {
    u8 pad[0x680];
    CC_00993270(CC_00993200*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct P { u8 p0[0x110]; f32 f110; };
struct G { u8 p0[0xCC]; f32 fCC; f32 fD0; };
class UnkVirt_0098A2D0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(s32, f32, s32, s32); virtual void v27(); virtual s32 v28();
};
class S : public UnkVirt_0098A2D0 {
public:
    u8 p20[0x594 - 0x20]; P* p594; u8 p598[0xA6C - 0x598];
    f32 fA6C; u8 pA70[8]; s32 wA78; u8 pA7C[8]; s32 wA84;
    u8 pA88[0xBEC - 0xA88]; s32 wBEC; u8 pBF0[0xC40 - 0xBF0]; CVector_MORAY vC40;
    u8 pC50[0xCEC - 0xC50]; u8 uCEC[0xD74 - 0xCEC]; CC_00993270* pD74[4]; u8 pD84[0xC];
    CVector_MORAY vD90; s32 wDA0; s32 wDA4; f32 fDA8;
};
extern "C" void* D_00872F94;
extern "C" void func_0098AA70(S*);
extern "C" f32 func_0039C0D0(P*);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" s32 func_002F37E0(void*);
extern "C" G* func_002EFB60();
extern "C" CVector_MORAY func_001F9D00(const CVector_MORAY*);
extern "C" CVector_MORAY func_001F93C0(const CVector_MORAY*);
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" void func_001F94D0(CVector_MORAY*, f32);
extern "C" void* func_001FE690(Q*);
extern "C" void* Bitset128_ConstructWithBit(Q*, s32);
extern "C" void* func_001FEF90(void*, void*, void*);
extern "C" s32 func_0098D780(S*, s32, s32, s32);
static inline void* mk() {
    Q qa;
    void* x = func_001FE690(&qa);
    Q qb;
    return func_001FEF90(D_00872F94, x, Bitset128_ConstructWithBit(&qb, 0x10));
}
extern "C" void func_0098A2D0(S* s) {
    func_0098AA70(s);
    if (s->wDA4 == 0) {
        P* q = s->p594;
        f32 f = q->f110;
        if (f >= func_0039C0D0(q) - 1.0f) {
            s->wA78 = 1;
            s->fA6C = 3600.0f;
        }
    }
    if (s->v28() == 0) return;
    CC_00993200 p;
    func_0067ECC8(&p, 0, 0x40);
    CC_002F3800 h(s->uCEC, 0);
    CVector_MORAY t = func_001F9D00(&s->vC40);
    p.w24 = func_002F37E0(s->uCEC);
    p.f28 = func_002EFB60()->fCC;
    p.f2C = func_002EFB60()->fD0;
    p.f30 = 100.0f;
    func_00984220(&p.a, &t);
    func_00984220(&p.b, &s->vD90);
    func_00984220(&p.b, &func_001F93C0(&p.b));
    func_001F94D0(&p.b, s->fDA8);
    p.w20 = mk();
    for (u32 i = 0; i < 4; i++) {
        if (s->pD74[i] == 0) {
            s->pD74[i] = new CC_00993270(&p);
            func_0098D780(s, 0x71FAE, 0, -1);
            break;
        }
    }
    s->v26(0, 1.0f, 0, 0);
    s->wA84 = 0;
    s->wA78 = 0;
    s->fA6C = 2.0f;
    s->wBEC = 4;
}
