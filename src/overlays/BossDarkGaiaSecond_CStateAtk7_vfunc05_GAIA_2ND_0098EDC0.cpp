#include "common.h"
struct CVector_GAIA_2ND;
extern "C" void func_001F94C0(CVector_GAIA_2ND*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    virtual ~CVector_GAIA_2ND() {}
};
struct P12_0098EDC0 { f32 x, y, z; };
struct CMessage_GAIA_2ND {
    u32 unk0; u32 unk4; u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct C_0086EF58 : CMessage_GAIA_2ND { CVector_GAIA_2ND* p; C_0086EF58(CVector_GAIA_2ND* v) : p(v) {} virtual ~C_0086EF58() {} };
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
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0098EDC0 {
public:
    char pad[0x1C];
    virtual void w0(); virtual f32 w1(); virtual void w2(); virtual void w3(); virtual void w4(); virtual void w5(); virtual void w6(); virtual void w7();
    V8(1) V8(2)
    virtual void v24(); virtual void v25(); virtual void v26(s32, s32, s32, f32); virtual void v27();
    virtual s32 v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
};
class UnkVirtG_0098EDC0 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND*);
};
class O : public UnkVirt_0098EDC0 {
public:
    char p1[0xAD8 - 0x20];
    char uAD8[0x13C4 - 0xAD8];
    f32 f13C4;
    char p2[0x5A00 - 0x13C8];
    s32 u5A00;
    char p3[0x5A08 - 0x5A04];
    f32 f5A08;
};
struct L_0098EDC0 { f32 f0; f32 f4; };
struct T {
    char p0[0x5C]; O* o; f32 f60; f32 f64; f32 f68; u8 b6C; char p6D[3];
    s32 h70[6]; char p88[0xB8 - 0x88]; s32 hB8; s32 hBC;
};
struct M_0098EDC0 { u8 b[0x40]; };
struct E12_0098EDC0 { u8 b[12]; };
struct E20_0098EDC0 { u8 b[8]; u8 c[8]; f32 f10; };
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
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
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
extern "C" u32 D_0099D230[];
extern "C" u8 D_0099D234[];
extern "C" f32 D_0099D23C[];
extern "C" u8 D_0099D2E4[];
extern "C" f32 D_0099D7C8[];
extern "C" f32 D_0099D7CC[];
extern "C" char D_007C2DD0[];
extern "C" char D_0099D8E8[];
extern "C" E20_0098EDC0 D_0099D860[];
struct PX_0098EDC0 { char p[0x14C]; char u14C[4]; };
struct PP_0098EDC0 { PX_0098EDC0* p; };
extern "C" PP_0098EDC0** D_00872D68;
extern "C" void* D_00872F48;
extern "C" UnkVirtG_0098EDC0* func_001ED790(void*, s32, s32);
extern "C" s32 func_002C5D30(u32 id, const void* a, s32 b, s32 c, f32 d);
extern "C" s32 func_002C5C30(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_002C50D0(void*, s32, P12_0098EDC0*);
extern "C" void func_001F97A0(P12_0098EDC0*, const CVector_GAIA_2ND*);
extern "C" void func_00985A60(O*, CVector_GAIA_2ND*, f32);
extern "C" CVector_GAIA_2ND func_00985C00(const CVector_GAIA_2ND&, const void*);
extern "C" SP func_001620C0(void*, const CO_00992360_00994490&, f32);
extern "C" void func_002AFBD0(void*, s32);
extern "C" s32 func_00985B40(O*, s32);
extern "C" s32 func_00988D60(O*, CVector_GAIA_2ND*, E20_0098EDC0*, void*, f32, f32);
extern "C" void func_00988F80(O*, s32);
extern "C" void func_0098F7D0(T*, f32);
extern "C" void func_0098F6E0(T*);
extern "C" void func_0098FA20(T*, f32);
static inline s32 sndAt(u8 flag, const void* pos) {
    u32 id = D_0099D230[0];
    if (flag) return func_002C5D30(id, pos, 0, 0, 500.0f);
    return func_002C5C30(id, 0, 0, 0);
}
static inline s32 snd(O* o, f32 sc) {
    u8 flag = D_0099D234[0];
    if (flag) {
        CVector_GAIA_2ND v;
        func_00985A60(o, &v, sc * D_0099D23C[0]);
        return sndAt(flag, &v);
    }
    return sndAt(flag, D_007C2DD0);
}
static inline void sndUpd(O* o, s32 h, f32 sc) {
    P12_0098EDC0 w;
    if (h != -1 && D_0099D234[0]) {
        CVector_GAIA_2ND v;
        func_00985A60(o, &v, sc * D_0099D23C[0]);
        func_001F97A0(&w, &v);
        SndMgr* m = Mgr();
        if (m && m->on && m->dev) func_002C50D0(m->dev, h, &w);
    }
}
static inline PX_0098EDC0* camObj() {
    PP_0098EDC0* p = *D_00872D68;
    return p ? p->p : 0;
}
static inline void sndUpd2(s32 h) {
    P12_0098EDC0 w;
    if (h != -1 && D_0099D2E4[0]) {
        CVector_GAIA_2ND v;
        func_00985C00(v, camObj()->u14C);
        func_001F97A0(&w, &v);
        SndMgr* m = Mgr();
        if (m && m->on && m->dev) func_002C50D0(m->dev, h, &w);
    }
}
static inline void fxKillIf(s32& h) {
    if (h != -1) {
        func_002AFBD0(FxMgr(), *(volatile s32*)&h);
        h = -1;
    }
}
static inline f32 mulf(f32 a, f32 b) { return a * b; }
extern "C" void BossDarkGaiaSecond_CStateAtk7_vfunc05_GAIA_2ND(T* t) {
    t->f68 += t->o->w1();
    O* o = t->o;
    f32 f = t->f68 * (0.45f * (0.5f * (*(volatile f32*)&o->f5A08 * 60.0f))) - 21.0f;
    if (!t->b6C) {
        if (!(f < D_0099D7C8[0] - o->f13C4)) func_0098F7D0(t, f);
    }
    O* p = t->o;
    switch (p->u5A00) {
    case 0:
        if (t->hB8 == -1) t->hB8 = snd(p, 1.0f);
        if (t->o->v28()) {
            t->o->v26(8, 1, 0, 0.2f);
            t->o->u5A00 = 1;
            t->f60 = 0.0f;
        }
        break;
    case 1:
        t->f60 += p->w1();
        if (t->f60 > t->f64) {
            t->o->v26(9, 0, 0, 0.2f);
            t->o->u5A00 = 2;
        }
        break;
    case 2:
        p->u5A00 = 3;
        break;
    case 3:
        if (!(p->v32() < D_0099D7C8[0])) {
            t->o->u5A00 = 4;
            if (t->hBC == -1) t->hBC = func_00985B40(t->o, 0xE);
            func_0098F6E0(t);
        }
        break;
    case 4: {
        CVector_GAIA_2ND pos;
        C_0086EF58 q(&pos);
        func_001ED790(D_00872F48, 0, 0)->v63(&q);
        pos.y += 0.6f;
        bool hit = false;
        for (u32 i = 0; i < 6; i++) {
            E20_0098EDC0* e = &D_0099D860[i];
            if (func_00988D60(t->o, &pos, e, e->c, 30.0f, e->f10)) hit = true;
        }
        if (hit) func_00988F80(t->o, 3);
        if (!(t->o->v32() < D_0099D7CC[0])) t->o->u5A00 = 5;
        break;
    }
    case 5:
        for (u32 i = 0; i < 6; i++) fxKillIf(t->h70[i]);
        if (t->o->v28()) {
            t->o->u5A00 = 6;
            CO_00992360_00994490 c(D_0099D8E8);
            func_001620C0(t->o->uAD8, c, 0.0f);
        }
        break;
    }
    func_0098FA20(t, f);
    sndUpd(t->o, t->hB8, 1.0f);
    sndUpd2(t->hBC);
}
