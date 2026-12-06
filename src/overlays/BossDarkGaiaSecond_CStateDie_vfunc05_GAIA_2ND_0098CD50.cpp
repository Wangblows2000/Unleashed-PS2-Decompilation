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
class UnkVirt_0098CD50 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
};
class O : public UnkVirt_0098CD50 {
public:
    char p1[0x4D0 - 0x20];
    char u4D0[0x40];
    char p2[0x5A00 - 0x510];
    s32 state;
};
struct T { char p0[0x5C]; O* o; s32 u60; u8 b64; };
struct G { char p0[0x34]; s32 u34; char p1[0x40 - 0x38]; char u40[0x40]; };
extern "C" G* D_00872F48;
extern "C" void func_001ECC90(G*, s32);
extern "C" void func_001FA490(void*, const void*);
extern "C" f32 func_001F7DE0();
extern "C" void func_001EE310(G*, f32);
struct E { u32 id; u8 flag; u8 pad[7]; f32 k; };
extern "C" u32 D_0099D260[];
extern "C" u8 D_0099D264[];
extern "C" f32 D_0099D26C[];
extern "C" char D_007C2DD0[];
extern "C" char D_0099D8E8[];
extern "C" s32 func_002C5D30(u32 id, const void* a, s32 b, s32 c, f32 d);
extern "C" s32 func_002C5C30(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_00985A60(O*, CVector_GAIA_2ND*, f32);
static inline s32 sndAt(u8 flag, const void* pos) {
    u32 id = D_0099D260[0];
    if (flag) return func_002C5D30(id, pos, 0, 0, 500.0f);
    return func_002C5C30(id, 0, 0, 0);
}
static inline s32 snd(O* o, f32 sc) {
    u8 flag = D_0099D264[0];
    if (flag) {
        CVector_GAIA_2ND v;
        func_00985A60(o, &v, sc * D_0099D26C[0]);
        return sndAt(flag, &v);
    }
    return sndAt(flag, D_007C2DD0);
}
extern "C" void BossDarkGaiaSecond_CStateDie_vfunc05_GAIA_2ND(T* t) {
    O* o = t->o;
    switch (o->state) {
    case 0:
        if (t->u60 == -1) {
            t->u60 = snd(o, 1.0f);
        }
        if (t->o->v32() < 150.0f) break;
        t->o->state = 1;
        break;
    case 1:
        if (t->b64) break;
        o->state = 2;
        G* g = D_00872F48;
        g->u34 = 1;
        func_001ECC90(g, 0);
        func_001FA490(D_00872F48->u40, t->o->u4D0);
        g = D_00872F48;
        func_001EE310(g, func_001F7DE0());
        t->b64 = 1;
        break;
    }
}
