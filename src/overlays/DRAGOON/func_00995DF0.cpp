#include "common.h"
struct P { u8 u0[0x9A8]; f32 u9A8; u8 p[0xBA0 - 0x9AC]; u8 uBA0[0x10]; };
struct OB { u8 u0[0x1C]; };
struct O : OB {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    u8 pad[0x4D0 - 0x20 - 0]; u8 u4D0[0x50]; u8 u520[0x80]; u8 u5A0[0x10]; u8 pad2[0xE74 - 0x5B0]; P* uE74; u8 pad3[0xE80 - 0xE78]; s32 uE80;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFA30(void* mgr, s32, void*);
extern "C" void func_001FA0A0(void*);
extern "C" void func_001FA0B0(void*, void*);
extern "C" void func_001F92E0(void*, void*);
extern "C" f32 func_001F94F0(void*, void*);
extern "C" void func_0023B010(void*, void*);
extern void* D_00873234;
extern s8 D_00874408;
extern u8 D_0099C5D0[];
extern u8 D_0099D630[];
extern "C" void func_00995DF0(O* s) {
    func_001FA0A0(s->u4D0);
    func_001F92E0(s->u520, s->u5A0);
    func_001FA0B0(s->u4D0, s->u520);
    if (!D_00873234) {
        if (!D_00874408) {
            func_002AF3C0(D_0099C5D0);
            __register_global_object(D_0099C5D0, (void*)func_002AF400, D_0099D630);
            D_00874408 = 1;
        }
        D_00873234 = D_0099C5D0;
    }
    func_002AFA30(D_00873234, s->uE80, s->u4D0);
    func_0023B010(s, s->u4D0);
    f32 r = s->uE74->u9A8;
    if (10.0f * r < func_001F94F0(s->uE74->uBA0, s->u520)) {
        s->v38();
    }
}
