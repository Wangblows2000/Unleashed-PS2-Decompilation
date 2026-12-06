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
class UnkVirt_0098AFC0 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5)
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 t);
    virtual void v27();
    virtual s32 v28();
};
struct E;
class O : public UnkVirt_0098AFC0 {
public:
    u8 p0[0x9DC - 0x20]; u8 u9DC[0xA4C - 0x9DC]; E* uA4C[14]; u8 p2[0xD64 - 0xA84]; s32 uD64; u8 p1[0xD78 - 0xD68]; f32 fD78; f32 fD7C; f32 fD80;
};
extern "C" void func_001F9760(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct E { u8 p0[0x824]; s32 u824; };
struct P { u8 p0[0x20]; CVector_BEETLE u20; u8 p1[0x90 - 0x30]; CVector_BEETLE u90; };
struct T { u8 p0[0x5C]; O* u5C; s32 u60; P* u64; s32* u68; };
extern "C" char D_00997958[];
extern "C" void func_004475C0(P*, CVector_BEETLE*);
extern "C" s32 func_00447530(P*, s32, f32, f32);
extern "C" s32 func_00680488();
extern "C" void func_002C1A00(void*, s32, s32);
extern "C" void func_009871D0(O*, s32);
extern "C" SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
static inline void Play(s32 id, s32 v) {
    SndMgr* m = Mgr();
    if (m && m->on && m->dev) func_002C1A00(m->dev, id, v);
}
static inline s32 AllDone(O* o) {
    s32 i = 0;
    goto test;
body:
    {
        E* e = o->uA4C[i];
        if (e) {
            if (e->u824) return 0;
        }
    }
    i++;
test:
    if (i < 14) goto body;
    return 1;
}
extern "C" void BossEggBeetle_CStateMissile2D_vfunc05_BEETLE(T* s) {
    {
        CVector_BEETLE p(s->u64->u90);
        func_004475C0(s->u64, &p);
    }
    switch (s->u5C->uD64) {
    case 0:
        s->u5C->fD7C += s->u5C->fD80;
        if (func_00447530(s->u64, 0, s->u5C->fD7C, s->u5C->fD78)) {
            CVector_BEETLE q(s->u64->u20);
            if (q.z >= 0.0f) s->u5C->fD80 = -0.02f;
            else s->u5C->fD80 = 0.02f;
            s->u5C->fD7C = 0.0f;
            s->u5C->uD64 = 1;
        }
        break;
    case 1:
        s->u5C->fD7C += s->u5C->fD80;
        if (func_00447530(s->u64, 1, s->u5C->fD7C, 0.0f)) {
            s->u5C->v26(2, 0, 0, 0.2f);
            s->u5C->uD64 = 2;
        }
        break;
    case 2:
        s->u5C->v26(11, 0, 0, 0.2f);
        s->u5C->uD64 = 3;
        break;
    case 3:
        if (s->u5C->v28()) {
            s->u5C->v26(12, 0, 0, 0.2f);
            s->u5C->uD64 = 4;
            s32 x;
            switch (func_00680488() % 2) {
            case 0: x = 1; break;
            default: x = 0; break;
            }
            Play(5, x);
        }
        break;
    case 4:
        if (s->u5C->v28()) {
            func_009871D0(s->u5C, s->u68[s->u60 - 1]);
            if (--s->u60 > 0) {
                s->u5C->v26(12, 0, 0, 0.2f);
            } else {
                s->u5C->v26(0, 1, 0, 0.2f);
                s->u5C->uD64 = 5;
            }
        }
        break;
    case 5:
        if (AllDone(s->u5C)) {
            CO_0098D2F0_0098F3A0 c(D_00997958);
            SP r = func_001620C0(s->u5C->u9DC, c, 0.0f);
        }
        break;
    }
}
