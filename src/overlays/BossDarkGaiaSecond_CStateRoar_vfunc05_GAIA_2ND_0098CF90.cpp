#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    virtual ~CVector_GAIA_2ND() {}
};
struct P16_0098CF90 { f32 x, y, z; };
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
class UnkVirt_0098CF90 {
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
class O : public UnkVirt_0098CF90 {
public:
    char p1[0xAD8 - 0x20];
    char uAD8[0x5A00 - 0xAD8];
    s32 u5A00;
};
struct T { char p0[0x5C]; O* o; s32 u60; s32 u64; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
struct SndMgr { u8 on; u8 p[3]; void* dev; };
extern SndMgr* D_00873264;
extern s8 D_00874458;
extern SndMgr D_009A0070[];
extern u8 D_009A0058[];
static inline SndMgr* Mgr() {
    if (!D_00873264) {
        if (!D_00874458) {
            func_002C2510(D_009A0070);
            __register_global_object(D_009A0070, (void*)func_002C2570, D_009A0058);
            D_00874458 = 1;
        }
        D_00873264 = D_009A0070;
    }
    return D_00873264;
}
extern "C" u32 D_0099D200[];
extern "C" u8 D_0099D204[];
extern "C" f32 D_0099D20C[];
extern "C" char D_007C2DD0[];
extern "C" char D_0099D8E8[];
extern "C" s32 func_002C5D30(u32 id, const void* a, s32 b, s32 c, f32 d);
extern "C" s32 func_002C5C30(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_002C50D0(void*, s32, P16_0098CF90*);
extern "C" void func_001F97A0(P16_0098CF90*, const CVector_GAIA_2ND*);
extern "C" void func_00985A60(O*, CVector_GAIA_2ND*, f32);
extern "C" SP func_001620C0(void*, const CO_00992360_00994490&, f32);
static inline s32 sndAt(u8 flag, const void* pos) {
    u32 id = D_0099D200[0];
    if (flag) return func_002C5D30(id, pos, 0, 0, 500.0f);
    return func_002C5C30(id, 0, 0, 0);
}
static inline s32 snd(O* o, f32 sc) {
    u8 flag = D_0099D204[0];
    if (flag) {
        CVector_GAIA_2ND v;
        func_00985A60(o, &v, sc * D_0099D20C[0]);
        return sndAt(flag, &v);
    }
    return sndAt(flag, D_007C2DD0);
}
static inline void sndSet(s32 h, P16_0098CF90 w) {
    SndMgr* m = Mgr();
    if (m && m->on && m->dev) func_002C50D0(m->dev, h, &w);
}
static inline void sndUpd(s32 h, O* o, f32 sc) {
    P16_0098CF90 w;
    if (h != -1 && D_0099D204[0]) {
        CVector_GAIA_2ND v;
        func_00985A60(o, &v, sc * D_0099D20C[0]);
        func_001F97A0(&w, &v);
        SndMgr* m = Mgr();
        if (m && m->on && m->dev) func_002C50D0(m->dev, h, &w);
    }
}
extern "C" void BossDarkGaiaSecond_CStateRoar_vfunc05_GAIA_2ND(T* t) {
    O* o = t->o;
    switch (o->u5A00) {
    case 0:
        o->u5A00 = 1;
        break;
    case 1:
        o->u5A00 = 2;
        break;
    case 2:
        if (o->v32() >= 50.0f) {
            if (t->u60 == -1) {
                t->u60 = snd(t->o, 1.0f);
            } else {
                sndUpd(t->u60, t->o, 1.0f);
            }
        }
        if (t->o->v28()) {
            t->o->u5A00 = 3;
            CO_00992360_00994490 c(D_0099D8E8);
            func_001620C0(t->o->uAD8, c, 0.0f);
        }
        break;
    }
}
