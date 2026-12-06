#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE() { func_001F94C0(this); }
    CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct R { f32 x, y, z, w; };
struct M { char b[0x40]; };
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) {}
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
struct O {
    u8 p0[0x530]; R u530; u8 p1[0x59C - 0x540]; u8 u59C[0x600 - 0x59C];
    CVector_BEETLE u600; R u610; CVector_BEETLE u620; f32 f630, f634, f638; u8 p2[0x640 - 0x63C]; CVector_BEETLE u640;
    u8 p3[0x654 - 0x650]; f32 f654; u8 p4[0x6A4 - 0x658]; f32 f6A4; u8 p5[0x710 - 0x6A8]; u8 u710[4];
};
struct T { u8 p0[0x5C]; O* u5C; };
struct Mg { u8 b[4]; };
extern Mg* D_00873234;
extern s8 D_008742FC;
extern Mg D_009999D0[];
extern u8 D_00999C90[];
extern "C" char D_007C2DE0[];
extern "C" char D_00998DC8[];
extern "C" void func_002AF3C0(Mg*);
extern "C" void func_002AF400(Mg*, s32);
static inline Mg* Mgr() {
    if (!D_00873234) {
        if (!D_008742FC) {
            func_002AF3C0(D_009999D0);
            __register_global_object(D_009999D0, (void*)func_002AF400, D_00999C90);
            D_008742FC = 1;
        }
        D_00873234 = D_009999D0;
    }
    return D_00873234;
}
extern "C" void func_001F92E0(CVector_BEETLE*, const CVector_BEETLE*);
extern "C" R func_001F8A70(const R&, const R&, f32);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001FA0B0(M*, const CVector_BEETLE*);
extern "C" void func_001F9E80(M*, const R*);
extern "C" void func_002AF780(Mg*, s32, M*, s32, s32);
extern "C" void func_00992C00(O*, void*, s32, s32);
extern "C" SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
extern "C" void func_00278B40(O*, const CVector_BEETLE*);
extern "C" void func_00278BB0(O*, const R*);
extern "C" void func_00279180(O*);
extern "C" void BossEggBeetleDice_CStateShoot_vfunc05_BEETLE(T* s) {
    CVector_BEETLE pos;
    O* o = s->u5C;
    R q;
    q.x = o->u530.x;
    q.y = o->u530.y;
    q.z = o->u530.z;
    q.w = o->u530.w;
    func_001F92E0(&o->u620, &o->u640);
    func_001F92E0(&s->u5C->u600, &s->u5C->u620);
    s->u5C->f6A4 += 0.05f;
    if (s->u5C->f6A4 > 1.0f) s->u5C->f6A4 = 1.0f;
    o = s->u5C;
    pos.x = o->u600.x + o->f630 * o->f6A4;
    pos.y = o->u600.y + o->f634 * o->f6A4;
    pos.z = o->u600.z + o->f638 * o->f6A4;
    q = func_001F8A70(q, o->u610, 0.1f);
    o = s->u5C;
    if (pos.y < o->f654 + 1.0f) {
        pos.y = o->f654;
        q = o->u610;
        M m;
        func_001FA490(&m, D_007C2DE0);
        func_001FA0B0(&m, &pos);
        func_001F9E80(&m, &q);
        func_002AF780(Mgr(), 0x7F, &m, 0, 1);
        func_00992C00(s->u5C, s->u5C->u710, 0, 0);
        {
            CO_0098D2F0_0098F3A0 c(D_00998DC8);
            SP r = func_001620C0(s->u5C->u59C, c, 0.0f);
        }
        CVector_BEETLE v(pos);
        v.y += 1.0f;
        func_00278B40(s->u5C, &v);
        func_00278BB0(s->u5C, &q);
        func_00279180(s->u5C);
        func_00278B40(s->u5C, &pos);
    } else {
        func_00278B40(o, &pos);
        func_00278BB0(s->u5C, &q);
        func_00279180(s->u5C);
    }
}
