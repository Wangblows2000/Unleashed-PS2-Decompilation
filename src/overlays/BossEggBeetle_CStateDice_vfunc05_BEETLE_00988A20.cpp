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
class UnkVirt_00988A20 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5)
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 t);
    virtual void v27();
    virtual s32 v28();
};
class O : public UnkVirt_00988A20 {
public:
    u8 p0[0x9DC - 0x20]; u8 u9DC[0xD64 - 0x9DC]; s32 uD64; u8 p1[0xD78 - 0xD68]; f32 fD78; f32 fD7C; f32 fD80;
};
struct P { u8 p0[0x70]; f32 f70; u8 p1[0x7C - 0x74]; s32 u7C; };
struct T { u8 p0[0x5C]; O* u5C; s32 u60; u8 p1[0x6C - 0x64]; P* u6C; };
extern "C" char D_00997938[];
extern "C" s32 func_00447BB0(P*);
extern "C" s32 func_00447B60(P*);
extern "C" s32 func_00447530(P*, s32, f32, f32);
extern "C" void func_00447C80(P*);
extern "C" s32 func_00680488();
extern "C" void func_002C1A00(void*, s32, s32);
extern "C" void func_009870B0(O*);
extern "C" SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
static inline void Play(s32 id, s32 v) {
    SndMgr* m = Mgr();
    if (m && m->on && m->dev) func_002C1A00(m->dev, id, v);
}
static inline s32 coin() {
    if (func_00680488() % 2 == 0) return 1;
    return 0;
}
extern "C" void BossEggBeetle_CStateDice_vfunc05_BEETLE(T* s) {
    switch (s->u5C->uD64) {
    case 0:
        if (func_00447BB0(s->u6C) && func_00447B60(s->u6C)) {
            P* p = s->u6C;
            f32 v = fabsf(p->f70);
            if (v >= 65.0f) {
                if (p->u7C == 0) {
                    s->u5C->fD80 = 0.02f;
                    s->u5C->fD78 = v - 65.0f;
                } else if (p->u7C == 1) {
                    s->u5C->fD80 = -0.02f;
                    s->u5C->fD78 = -(v - 65.0f);
                }
            } else {
                if (p->u7C == 0) {
                    s->u5C->fD80 = -0.02f;
                    s->u5C->fD78 = -(65.0f - v);
                } else if (p->u7C == 1) {
                    s->u5C->fD80 = 0.02f;
                    s->u5C->fD78 = 65.0f - v;
                }
            }
            s->u5C->fD7C = 0.0f;
            s->u5C->uD64 = 1;
        }
        break;
    case 1:
        s->u5C->fD7C += s->u5C->fD80;
        if (func_00447530(s->u6C, 1, s->u5C->fD7C, s->u5C->fD78)) {
            s->u5C->v26(2, 0, 0, 0.2f);
            s->u5C->uD64 = 2;
        }
        break;
    case 2:
        if (s->u5C->v28()) {
            s32 x;
            switch (func_00680488() % 2) {
            case 0: x = 1; break;
            default: x = 0; break;
            }
            Play(5, x);
            s->u5C->v26(3, 0, 0, 0.2f);
            s->u5C->uD64 = 3;
        }
        break;
    case 3:
        if (s->u5C->v28()) {
            func_009870B0(s->u5C);
            if (--s->u60 > 0) {
                s->u5C->v26(4, 0, 0, 0.2f);
            } else {
                s->u5C->v26(5, 0, 0, 0.2f);
                s->u5C->uD64 = 4;
            }
        }
        break;
    case 4:
        if (s->u5C->v28()) {
            func_00447C80(s->u6C);
            CO_0098D2F0_0098F3A0 c(D_00997938);
            SP r = func_001620C0(s->u5C->u9DC, c, 0.0f);
        }
        break;
    }
}
