#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    virtual ~CVector_GAIA_2ND() {}
};
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_00992360_00994490 {
    char pad[0xC];
    CO_00992360_00994490(const char* s);
    ~CO_00992360_00994490();
};
class UnkVirt_0098DAB0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
};
struct S_0098DAB0 {
    char p0[0x2C]; f32 f2C; f32 f30; f32 f34; f32 f38; f32 f3C;
    void reset(f32 f) {
        f30 = f2C;
        f34 = 1.0f;
        f38 = 0.0f;
        if (f > 0.0f) {
            f3C = f;
        } else {
            f3C = 0.0f;
            f2C = f34;
        }
    }
};
class O : public UnkVirt_0098DAB0 {
public:
    char p1[0xAD8 - 0x20];
    char uAD8[0xFB8 - 0xAD8];
    S_0098DAB0 sFB8;
    char p2[0x133C - 0xFF8];
    f32 f133C;
    char p3[0x5A00 - 0x1340];
    s32 u5A00;
};
struct T { char p0[0x5C]; O* o; s32 u60; s32 u64; };
extern "C" char D_007C2DD0[];
extern "C" char D_0099D8E8[];
extern "C" s32 func_002C5D30(u32 id, const void* a, s32 b, s32 c, f32 d);
extern "C" s32 func_002C5C30(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_00985A60(O*, CVector_GAIA_2ND*, f32);
extern "C" SP func_001620C0(void*, const CO_00992360_00994490&, f32);
#define SND(name, ID, FL, K) \
extern "C" u32 ID[]; extern "C" u8 FL[]; extern "C" f32 K[]; \
static inline s32 name##At(u8 flag, const void* pos) { \
    u32 id = ID[0]; \
    if (flag) return func_002C5D30(id, pos, 0, 0, 500.0f); \
    return func_002C5C30(id, 0, 0, 0); \
} \
static inline s32 name(O* o, f32 sc) { \
    u8 flag = FL[0]; \
    if (flag) { \
        CVector_GAIA_2ND v; \
        func_00985A60(o, &v, sc * K[0]); \
        return name##At(flag, &v); \
    } \
    return name##At(flag, D_007C2DD0); \
}
SND(sndA, D_0099D290, D_0099D294, D_0099D29C)
SND(sndB, D_0099D2A0, D_0099D2A4, D_0099D2AC)
extern "C" void BossDarkGaiaSecond_CStateOpenEye_vfunc05_GAIA_2ND(T* t) {
    O* o = t->o;
    switch (o->u5A00) {
    case 0: {
        if (t->u60 == -1) t->u60 = sndA(o, 1.0f);
        if (t->o->v32() < 130.0f) break;
        if (t->u64 == -1) t->u64 = sndB(t->o, 1.0f);
        O* p = t->o;
        S_0098DAB0* s = &p->sFB8;
        f32 f = p->f133C;
        s->f30 = s->f2C;
        s->f34 = 1.0f;
        s->f38 = 0.0f;
        if (f > 0.0f) {
            s->f3C = f;
        } else {
            s->f3C = 0.0f;
            s->f2C = s->f34;
        }
        t->o->u5A00 = 1;
        break;
    }
    case 1:
        if (o->v28()) {
            t->o->u5A00 = 2;
            CO_00992360_00994490 c(D_0099D8E8);
            func_001620C0(t->o->uAD8, c, 0.0f);
        }
        break;
    }
}
