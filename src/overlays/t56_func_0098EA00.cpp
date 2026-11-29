#include "common.h"
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0290[];
static inline void FxInit() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            __register_global_object(D_009A02A0, (void*)func_002AF400, D_009A0290);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
}
struct M_0098EA00 { u8 b[0x40]; };
struct E12_0098EA00 { u8 b[12]; };
struct E8_0098EA00 { u8 b[8]; };
class UnkVirt_0098EA00 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31();
    virtual f32 v32();
};
class O : public UnkVirt_0098EA00 {
public:
    char p0[0x4D0 - 0x20];
    char u4D0[0x594 - 0x4D0];
    void* u594;
    char p1[0x13C0 - 0x598];
    f32 f13C0;
    char p2[0x5A1C - 0x13C4];
    s32 u5A1C;
};
struct T { char p0[0x5C]; O* o; s32 u60; char p1[0x68 - 0x64]; s32 h68; s32 h6C; s32 h70; };
extern "C" E12_0098EA00 D_0099D050[];
extern "C" E8_0098EA00 D_0099D7B0[];
extern "C" s32 D_0099D790[];
extern "C" f32 D_0099D1D0[];
extern "C" f32 D_0099D1D4[];
extern "C" f32 D_0099D1D8[];
extern "C" s32 func_0098A4B0(O*, M_0098EA00*, E12_0098EA00*, E8_0098EA00*, f32, f32);
extern "C" void func_0098A340(O*, M_0098EA00*, E12_0098EA00*, E8_0098EA00*);
extern "C" void func_002AFBD0(void*, s32);
extern "C" void func_002AFA30(void*, s32, M_0098EA00*);
extern "C" void func_0039CCF0(void*, s32, M_0098EA00*, void*);
extern "C" void func_001FA0D0(M_0098EA00*, f32, f32, f32);
extern "C" void func_001FA090(M_0098EA00*, f32, f32, f32);
static inline void* FxMgr() { FxInit(); return D_00873234; }
static inline void fxKill(s32& h) { func_002AFBD0(FxMgr(), *(volatile s32*)&h); h = -1; }
static inline void fxMove(s32& h, M_0098EA00* m) { func_002AFA30(FxMgr(), *(volatile s32*)&h, m); }
extern "C" void func_0098EA00(T* t) {
    M_0098EA00 m;
    if (t->h68 != -1) {
        O* o = t->o;
        s32 idx = o->u5A1C;
        f32 f = o->v32();
        if (func_0098A4B0(t->o, &m, &D_0099D050[t->u60], &D_0099D7B0[idx], f, o->f13C0)) {
            fxKill(t->h68);
        } else {
            fxMove(t->h68, &m);
        }
    }
    if (t->h6C != -1) {
        s32 k = *(volatile s32*)&t->o->u5A1C;
        func_0098A340(t->o, &m, &D_0099D050[t->u60], &D_0099D7B0[k]);
        fxMove(t->h6C, &m);
    }
    if (t->h70 != -1) {
        func_0039CCF0(t->o->u594, D_0099D790[t->u60], &m, t->o->u4D0);
        func_001FA0D0(&m, D_0099D1D0[0], D_0099D1D4[0], D_0099D1D8[0]);
        func_001FA090(&m, 30.0f, 30.0f, 30.0f);
        fxMove(t->h70, &m);
    }
}
