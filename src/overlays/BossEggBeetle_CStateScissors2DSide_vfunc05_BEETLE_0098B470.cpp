#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" f32 fabsf(f32);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
struct SndMgr { u8 on; u8 p[7]; void* dev; };
extern SndMgr* D_00873264;
extern s8 D_00874304;
extern SndMgr D_00999A40[];
extern u8 D_00999A28[];
static inline SndMgr* Mgr() {
    if (!D_00873264) {
        if (!D_00874304) {
            func_002C2510(D_00999A40);
            __register_global_object(D_00999A40, (void*)func_002C2570, D_00999A28);
            D_00874304 = 1;
        }
        D_00873264 = D_00999A40;
    }
    return D_00873264;
}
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
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_0098B470 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5)
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 t);
    virtual void v27();
    virtual s32 v28();
    virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
    virtual f32 v33();
};
class O : public UnkVirt_0098B470 {
public:
    u8 p0[0x9DC - 0x20]; u8 u9DC[0xD64 - 0x9DC]; s32 uD64; s32 uD68; u8 p1[0xD78 - 0xD6C]; f32 fD78; f32 fD7C; f32 fD80; f32 fD84;
};
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE() { func_001F94C0(this); }
    CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct P { u8 p0[0x28]; f32 f28; u8 p1[0x74 - 0x2C]; f32 f74; u8 p2[0x90 - 0x78]; CVector_BEETLE u90; };
struct T { u8 p0[0x5C]; O* u5C; P* u60; s32 u64; s32 u68; };
extern "C" s32 D_00872AB0;
extern "C" char D_00997958[];
extern "C" void func_004475C0(P*, CVector_BEETLE*);
extern "C" s32 func_00447530(P*, s32, f32, f32);
extern "C" s32 func_00447B20(P*, f32, f32);
extern "C" SP func_0098B9B0(P*);
extern "C" void func_00238560(void*, CVector_BEETLE*, f32);
extern "C" void func_00987590(O*, s32);
extern "C" void func_00987EF0(O*, s32);
extern "C" void func_0098C600(O*, s32);
extern "C" void func_00988330(O*, void*, s32, s32);
extern "C" s32 func_00680488();
extern "C" void func_002C1A00(void*, s32, s32);
extern "C" SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
static inline void Play(s32 id, s32 v) {
    SndMgr* m = Mgr();
    if (m && m->on && m->dev) func_002C1A00(m->dev, id, v);
}
extern "C" void BossEggBeetle_CStateScissors2DSide_vfunc05_BEETLE(T* s) {
    if (s->u5C->uD64 <= 0) {
        CVector_BEETLE p(s->u60->u90);
        func_004475C0(s->u60, &p);
    } else {
        CVector_BEETLE v;
        SP r = func_0098B9B0(s->u60);
        func_00238560(r.px, &v, s->u60->f74 + s->u60->f28);
        func_004475C0(s->u60, &v);
    }
    func_00987590(s->u5C, 1);
    func_00987EF0(s->u5C, 1);
    O* o = s->u5C;
    switch (o->uD64) {
    case 0:
        o->fD7C += o->fD80;
        if (func_00447530(s->u60, 0, s->u5C->fD7C, s->u5C->fD78) && func_00447B20(s->u60, 0.1f, 0.2f)) {
            s->u5C->fD7C = 0.0f;
            s->u5C->fD78 = -13.0f;
            s->u5C->uD64 = 1;
        }
        break;
    case 1: {
        func_00447B20(s->u60, 0.1f, 0.2f);
        O* q = s->u5C;
        if (q->v32() > q->fD84) func_0098C600(q, 0);
        s->u5C->uD68--;
        if (s->u5C->uD68 <= 0) {
            if (s->u64 > 0) {
                s->u68 = 0;
                s->u5C->v26(9, 0, 0, 0.2f);
                func_00987590(s->u5C, 0);
                func_0098C600(s->u5C, 1);
                func_00988330(s->u5C, (u8*)s->u5C + 0xEC8, 0, 0);
                s->u5C->fD7C = 0.0f;
                s->u5C->uD64 = 2;
                s32 x;
                switch (func_00680488() % 2) {
                case 0: x = 1; break;
                default: x = 0; break;
                }
                Play(5, x);
            } else {
                s->u5C->v26(7, 0, 0, 0.2f);
                s->u5C->fD7C = 0.0f;
                s->u5C->uD64 = 4;
            }
        }
        break;
    }
    case 2:
        o->fD7C += o->fD80;
        func_00447530(s->u60, 0, s->u5C->fD7C, s->u5C->fD78);
        if (s->u68 == 0) {
            f32 a = s->u5C->v32();
            if (a / s->u5C->v33() >= 0.5f) {
                func_00988330(s->u5C, (u8*)s->u5C + 0xED4, 0, 0);
                s->u68 = 1;
            }
        }
        if (s->u5C->v28()) {
            s->u64--;
            s->u5C->v26(10, 0, 0, 0.2f);
            func_00987590(s->u5C, 2);
            func_00987EF0(s->u5C, 0);
            s->u5C->uD68 = D_00872AB0;
            s->u5C->uD64 = 1;
        }
        break;
    case 4:
        o->fD7C -= o->fD80;
        if (func_00447530(s->u60, 0, s->u5C->fD7C, -20.0f)) {
            CO_0098D2F0_0098F3A0 c(D_00997958);
            SP r = func_001620C0(s->u5C->u9DC, c, 0.0f);
        }
        break;
    }
}
