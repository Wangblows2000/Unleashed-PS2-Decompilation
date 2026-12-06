#include "common.h"
struct MB { u8 u0[0x1C]; };
struct M : MB {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(f32, s32, s32, s32);
    u8 p[0x1340 - 0x20]; f32 u1340; u8 p2[0x5A00 - 0x1344]; s32 u5A00; u8 p3[0x5A0C - 0x5A04]; f32 u5A0C;
};
struct O { u8 u0[0x5C]; M* u5C; f32 u60; f32 u64; s32 u68; u8 u6C; u8 pp[3]; s32 a70[6]; s32 a88[6]; s32 aA0[6]; s32 uB8; s32 uBC; };
extern "C" M* func_00164070();
extern "C" void func_0098F8E0(O*);
extern "C" void func_0098FA20(O*, f32);
extern "C" void BossDarkGaiaSecond_CStateAtk7_vfunc04_GAIA_2ND(O* s) {
    s->u5C = func_00164070();
    s->uBC = -1;
    s->uB8 = -1;
    s->u6C = 0;
    for (u32 i = 0; i < 6; i++) {
        s->a70[i] = -1;
        s->a88[i] = -1;
        s->aA0[i] = -1;
    }
    s->u5C->v26(0.2f, 7, 0, 0);
    s->u5C->u5A0C = 1.0f;
    s->u5C->u5A00 = 0;
    func_0098F8E0(s);
    func_0098FA20(s, 0.0f);
    s->u60 = 0.0f;
    s->u68 = 0;
    s->u64 = s->u5C->u1340;
}
