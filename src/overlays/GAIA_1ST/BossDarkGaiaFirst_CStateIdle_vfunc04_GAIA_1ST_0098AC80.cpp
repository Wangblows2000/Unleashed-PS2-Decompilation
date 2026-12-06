#include "common.h"
struct MB { u8 u0[0x1C]; };
struct M : MB {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); 
    virtual void v26(s32, s32, s32, f32);
    u8 pad[0xE98 - 0x20]; u8 tbl[6][16]; u8 pad2[0x1050 - 0xE98 - 96]; f32 f1050; s32 w1054; s32 w1058; s32 w105C;
};
extern "C" M* func_00164070();
extern "C" s32 func_00680488();
extern "C" void func_00985730(M*, s32, s32);
extern s32 D_0098EB60[];
extern "C" void BossDarkGaiaFirst_CStateIdle_vfunc04_GAIA_1ST() {
    M* m = func_00164070();
    m->v26(0xC, 1, 0, 0.1f);
    m->w1054 = -1;
    m->w1058 = -1;
    if (m->f1050 <= 0.0f) {
        s32 r = func_00680488() % 16;
        m->f1050 = (f32)D_0098EB60[m->tbl[m->w105C][r]];
    }
    func_00985730(m, 4, 0);
    func_00985730(m, 5, 0);
}
