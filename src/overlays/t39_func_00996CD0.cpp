#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern void* D_00873234;
extern s8 D_00874408;
extern u8 D_0099C5D0[];
extern u8 D_0099D680[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00874408) {
            func_002AF3C0(D_0099C5D0);
            __register_global_object(D_0099C5D0, (void*)func_002AF400, D_0099D680);
            D_00874408 = 1;
        }
        D_00873234 = D_0099C5D0;
    }
    return D_00873234;
}
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
struct CO_00989500_00985050 {
    f32 x, y, z; u32 w;
    CO_00989500_00985050(f32 a, f32 b, f32 c);
    ~CO_00989500_00985050();
};
typedef CO_00989500_00985050 V;
struct P {
    u8 p0[0xE0]; s32 wE0; u8 pE4[0x594 - 0xE4]; u8* p594; u8 p598[0x9A8 - 0x598]; f32 f9A8;
    u8 p9AC[0xBA0 - 0x9AC]; u8 uBA0[0xCCC - 0xBA0]; f32 fCCC; u8 pCD0[0xF94 - 0xCD0]; u8 uF94[4];
};
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
};
class S : public B {
public:
    u8 p20[0x4D0 - 0x20]; M m4D0; u8 p510[0x10]; u8 u520[0x5A0 - 0x520]; u8 u5A0[0x20]; u8 u5C0[0xEB0 - 0x5C0];
    s32 wEB0; P* pEB4; f32 fEB8; u8 pEBC[4]; s32 wEC0; s32 wEC4; s32 wEC8; s32 wECC;
};
extern "C" void func_00996780(S*);
extern "C" void func_009898D0(P*, s32);
extern "C" void func_00987770(P*, f32, f32);
extern "C" void func_009860B0(P*, s32);
extern "C" void func_00985B40(P*, s32, const char*, s32, f32, f32, f32, f32, f32, f32);
extern "C" void func_00985D30(P*, s32, void*, s32, f32, f32, f32, f32, f32, f32);
extern "C" void func_00989590(P*, s32, s32, s32, void*);
extern "C" s32 func_009896B0(P*, s32, s32, void*);
extern "C" void func_0023B0A0(S*, s32);
extern "C" void* func_00164120(void* p);
extern "C" s32 func_0098C200(void* p, const char* a);
extern "C" void func_009970B0(void*, const void*);
extern "C" void func_001FA0A0(void*);
extern "C" void func_001FA0B0(void*, const void*);
extern "C" f32* func_009970A0(P*);
extern "C" f32* func_00997090(P*);
extern "C" u8* func_00997080(P*);
extern "C" V func_009858E0(const V&, const void*);
extern "C" V func_00985890(void*, const V&);
extern "C" void Vec3_Normalize(void*);
extern "C" void func_00997050(void*, f32);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_002AFA30(void*, s32, M*);
extern "C" void func_0023B010(S*, void*);
extern "C" f32 func_001F94F0(const void*, const void*);
extern f32 D_0099BAF8[];
extern "C" const char* const D_0099BB48[];
extern "C" const char* const D_0099BB28[];
extern "C" void func_00996CD0(S* s) {
    switch (s->wEC4) {
    case 0: {
        func_00996780(s);
        s->fEB8 += 0.038f;
        if (1.0f < s->fEB8) s->fEB8 = 1.0f;
        P* p = s->pEB4;
        if (p->wE0 == 0x11 && p->fCCC <= *(f32*)(p->p594 + 0x110)) {
            func_009898D0(p, s->wECC);
            func_00987770(s->pEB4, 10.0f * D_0099BAF8[0], 1.0f);
            func_009860B0(s->pEB4, 0xC2);
            s->wEC0 = 0;
            func_00985B40(s->pEB4, 0xC3, D_0099BB48[0], 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            func_00985D30(s->pEB4, 0xB6, &s->m4D0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            func_00989590(s->pEB4, 0x224AE, 3, -1, s->u520);
            s->wEC8 = func_009896B0(s->pEB4, 0x324AE, 3, s->u520);
            func_0023B0A0(s, 1);
            s->wEC4 = 1;
        } else if (func_0098C200(func_00164120(p->uF94), D_0099BB28[0])) {
            s->v38();
        }
        break;
    }
    case 1: {
        func_009970B0(s->u520, s->u5A0);
        func_001FA0A0(&s->m4D0);
        func_001FA0B0(&s->m4D0, s->u520);
        f32* a = func_009970A0(s->pEB4);
        f32* b = func_00997090(s->pEB4);
        f32* c = func_009970A0(s->pEB4);
        func_00985890(s->u5C0, func_009858E0(V(a[0], b[1], c[2]), s->u520));
        Vec3_Normalize(s->u5C0);
        func_00997050(s->u5C0, *(f32*)(func_00997080(s->pEB4) + 0x148));
        func_009970B0(s->u5A0, s->u5C0);
        Vec3_Normalize(s->u5A0);
        func_00997050(s->u5A0, *(f32*)(func_00997080(s->pEB4) + 0x144));
        break;
    }
    }
    M m(s->m4D0);
    func_001FA090(&m, s->fEB8, s->fEB8, s->fEB8);
    func_002AFA30(mgr(), s->wEB0, &m);
    func_0023B010(s, &s->m4D0);
    f32 r = s->pEB4->f9A8;
    if (10.0f * r < func_001F94F0(s->pEB4->uBA0, s->u520)) s->v38();
}
