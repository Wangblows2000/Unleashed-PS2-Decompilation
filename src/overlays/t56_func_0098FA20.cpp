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
struct M_0098FA20 { u8 b[0x40]; };
struct E12_0098FA20 { u8 b[12]; };
struct E8_0098FA20 { u8 b[8]; };
class UnkVirt_0098FA20 {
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
class O : public UnkVirt_0098FA20 {
public:
    char p0[0x4D0 - 0x20];
    char u4D0[0x594 - 0x4D0];
    void* u594;
    char p1[0x13C0 - 0x598];
    f32 f13C0;
    f32 f13C4;
    char p2[0x5A1C - 0x13C8];
    s32 u5A1C;
};
struct T { char p0[0x5C]; O* o; char p1[0x70 - 0x60]; s32 h70[6]; s32 h88[6]; s32 hA0[6]; };
extern "C" E12_0098FA20 D_0099D0A0[];
extern "C" E8_0098FA20 D_0099D7B0[];
extern "C" s32 D_0099D790[];
extern "C" const f32 D_0099D1D0[];
extern "C" const f32 D_0099D1D4[];
extern "C" const f32 D_0099D1D8[];
extern "C" s32 func_0098A4B0(O*, M_0098FA20*, E12_0098FA20*, E8_0098FA20*, f32, f32);
extern "C" void func_0098A340(O*, M_0098FA20*, E12_0098FA20*, E8_0098FA20*);
extern "C" void func_002AFBD0(void*, s32);
extern "C" void func_002AFA30(void*, s32, M_0098FA20*);
extern "C" void func_0039CCF0(void*, s32, M_0098FA20*, void*);
extern "C" void func_001FA0D0(M_0098FA20*, f32, f32, f32);
extern "C" void func_001FA090(M_0098FA20*, f32, f32, f32);
static inline void* FxMgr() { FxInit(); return D_00873234; }
static inline void fxKill(s32& h) { func_002AFBD0(FxMgr(), h); h = -1; }
static inline void fxMove(s32& h, M_0098FA20* m) { func_002AFA30(FxMgr(), h, m); }
extern "C" void func_0098FA20(T* t, f32 a) {
    M_0098FA20 m;
    for (u32 i = 0; i < 6; i++) {
        if (t->h88[i] != -1) {
            O* o = t->o;
            if (func_0098A4B0(o, &m, &D_0099D0A0[i], &D_0099D7B0[o->u5A1C], a, o->f13C4)) {
                fxKill(t->h88[i]);
            } else {
                fxMove(t->h88[i], &m);
            }
        }
        if (t->h70[i] != -1) {
            func_0098A340(t->o, &m, &D_0099D0A0[i], &D_0099D7B0[t->o->u5A1C]);
            fxMove(t->h70[i], &m);
        }
        if (t->hA0[i] != -1) {
            func_0039CCF0(t->o->u594, D_0099D790[i], &m, t->o->u4D0);
            func_001FA0D0(&m, D_0099D1D0[0], D_0099D1D4[0], D_0099D1D8[0]);
            func_001FA090(&m, 30.0f, 30.0f, 30.0f);
            fxMove(t->hA0[i], &m);
        }
    }
}
