#include "common.h"
struct CVector_GAIA_2ND;
extern "C" void func_001F94C0(CVector_GAIA_2ND*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    virtual ~CVector_GAIA_2ND() {}
};
struct P12_0098E140 { f32 x, y, z; };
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
class UnkVirt_0098E140 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2)
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
};
class UnkVirtG_0098E140 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND*);
};
class O : public UnkVirt_0098E140 {
public:
    char p1[0xAD8 - 0x20];
    char uAD8[0x13BC - 0xAD8];
    f32 f13BC;
    f32 f13C0;
    char p2[0x5A00 - 0x13C4];
    s32 u5A00;
    char p3[0x5A0C - 0x5A04];
    f32 f5A0C;
    char p4[0x5A1C - 0x5A10];
    s32 u5A1C;
};
struct L_0098E140 { f32 f0; f32 f4; };
struct T {
    char p0[0x5C]; O* o; s32 u60; char p1[0x68 - 0x64];
    s32 h68; s32 h6C; char p2[0x74 - 0x70]; s32 h74; s32 h78; L_0098E140* p7C;
};
struct M_0098E140 { u8 b[0x40]; };
struct E12_0098E140 { u8 b[12]; };
struct E20_0098E140 { u8 b[8]; u8 c[8]; f32 f10; };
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
extern "C" u32 D_0099D220[];
extern "C" u8 D_0099D224[];
extern "C" f32 D_0099D22C[];
extern "C" u8 D_0099D2D4[];
extern "C" char D_007C2DD0[];
extern "C" char D_0099D8E8[];
extern "C" E12_0098E140 D_0099D050[];
extern "C" L_0098E140 D_0099D7B0[];
extern "C" L_0098E140 D_0099D7B4[];
extern "C" E20_0098E140 D_0099D7E0[];
struct PX_0098E140 { char p[0x14C]; char u14C[4]; };
struct PP_0098E140 { PX_0098E140* p; };
extern "C" PP_0098E140** D_00872D68;
extern "C" void* D_00872F48;
extern "C" UnkVirtG_0098E140* func_001ED790(void*, s32, s32);
extern "C" s32 func_002C5D30(u32 id, const void* a, s32 b, s32 c, f32 d);
extern "C" s32 func_002C5C30(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_002C50D0(void*, s32, P12_0098E140*);
extern "C" void func_001F97A0(P12_0098E140*, const CVector_GAIA_2ND*);
extern "C" void func_00985A60(O*, CVector_GAIA_2ND*, f32);
extern "C" CVector_GAIA_2ND func_00985C00(const CVector_GAIA_2ND&, const void*);
extern "C" SP func_001620C0(void*, const CO_00992360_00994490&, f32);
extern "C" s32 func_0098A4B0(O*, M_0098E140*, E12_0098E140*, L_0098E140*, f32, f32);
extern "C" void func_0098A340(O*, M_0098E140*, E12_0098E140*, L_0098E140*);
extern "C" s32 func_002AF780(void*, s32, M_0098E140*, O*, s32);
extern "C" void func_002AFBD0(void*, s32);
extern "C" s32 func_00985B40(O*, s32);
extern "C" s32 func_00988D60(O*, CVector_GAIA_2ND*, E20_0098E140*, void*, f32, f32);
extern "C" void func_00988F80(O*, s32);
extern "C" void func_0098EA00(T*);
static inline s32 sndAt(u8 flag, const void* pos) {
    u32 id = D_0099D220[0];
    if (flag) return func_002C5D30(id, pos, 0, 0, 500.0f);
    return func_002C5C30(id, 0, 0, 0);
}
static inline s32 snd(O* o, f32 sc) {
    u8 flag = D_0099D224[0];
    if (flag) {
        CVector_GAIA_2ND v;
        func_00985A60(o, &v, sc * D_0099D22C[0]);
        return sndAt(flag, &v);
    }
    return sndAt(flag, D_007C2DD0);
}
static inline void sndUpd(O* o, s32 h, f32 sc) {
    P12_0098E140 w;
    if (h != -1 && D_0099D224[0]) {
        CVector_GAIA_2ND v;
        func_00985A60(o, &v, sc * D_0099D22C[0]);
        func_001F97A0(&w, &v);
        SndMgr* m = Mgr();
        if (m && m->on && m->dev) func_002C50D0(m->dev, h, &w);
    }
}
static inline PX_0098E140* camObj() {
    PP_0098E140* p = *D_00872D68;
    return p ? p->p : 0;
}
static inline void sndUpd2(s32 h) {
    P12_0098E140 w;
    if (h != -1 && D_0099D2D4[0]) {
        CVector_GAIA_2ND v;
        func_00985C00(v, camObj()->u14C);
        func_001F97A0(&w, &v);
        SndMgr* m = Mgr();
        if (m && m->on && m->dev) func_002C50D0(m->dev, h, &w);
    }
}
extern "C" void BossDarkGaiaSecond_CStateAtkNormal_vfunc05_GAIA_2ND(T* t) {
    O* o = t->o;
    if (o->f5A0C != o->f13BC) {
        if (o->v32() >= t->p7C->f4) t->o->f5A0C = t->o->f13BC;
    }
    O* p = t->o;
    switch (p->u5A00) {
    case 0: {
        if (t->h74 == -1) t->h74 = snd(p, 1.0f);
        O* q = t->o;
        s32 idx = q->u5A1C;
        if (q->v32() < D_0099D7B0[idx].f0 - q->f13C0) break;
        t->o->u5A00 = 1;
        if (t->h68 != -1) break;
        O* r = t->o;
        s32 idx2 = r->u5A1C;
        f32 f = r->v32();
        M_0098E140 m;
        func_0098A4B0(t->o, &m, &D_0099D050[t->u60], &D_0099D7B0[idx2], f, r->f13C0);
        t->h68 = func_002AF780(FxMgr(), 0xF4, &m, t->o, 0);
        break;
    }
    case 1: {
        s32 idx = p->u5A1C;
        if (p->v32() < D_0099D7B0[idx].f0) break;
        t->o->u5A00 = 2;
        if (t->h78 == -1) t->h78 = func_00985B40(t->o, 0xD);
        M_0098E140 m;
        s32 k = *(volatile s32*)&t->o->u5A1C;
        func_0098A340(t->o, &m, &D_0099D050[t->u60], &D_0099D7B0[k]);
        t->h6C = func_002AF780(FxMgr(), 0xE8, &m, t->o, 0);
        break;
    }
    case 2: {
        CVector_GAIA_2ND pos;
        C_0086EF58 q(&pos);
        func_001ED790(D_00872F48, 0, 0)->v63(&q);
        pos.y += 0.6f;
        E20_0098E140* e = &D_0099D7E0[t->u60];
        if (func_00988D60(t->o, &pos, e, e->c, 30.0f, e->f10)) func_00988F80(t->o, t->o->u5A1C);
        O* r = t->o;
        s32 idx = r->u5A1C;
        if (!(r->v32() < D_0099D7B4[idx].f0)) t->o->u5A00 = 3;
        break;
    }
    case 3:
        if (t->h6C != -1) {
            func_002AFBD0(FxMgr(), *(volatile s32*)&t->h6C);
            t->h6C = -1;
        }
        if (t->o->v28()) {
            t->o->u5A00 = 4;
            CO_00992360_00994490 c(D_0099D8E8);
            func_001620C0(t->o->uAD8, c, 0.0f);
        }
        break;
    }
    func_0098EA00(t);
    sndUpd(t->o, t->h74, 1.0f);
    sndUpd2(t->h78);
}
