#include "common.h"
extern "C" void func_002AFBD0(void*, s32);
struct Mgr_0098F510 {
    u8 b[8];
    void Stop(const s32& h) { func_002AFBD0(this, h); }
};
extern "C" {
extern Mgr_0098F510* D_00873234;
extern s8 D_00874464;
extern Mgr_0098F510 D_009A02A0[];
extern u8 D_009A0290[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
}
inline void InitInst_0098F510() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            func_00539F80(D_009A02A0, (void*)func_002AF400, D_009A0290);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
}
inline void StopH_0098F510(s32& h) {
    if (h != -1) {
        InitInst_0098F510();
        func_002AFBD0(D_00873234, *(volatile s32*)&h);
        h = -1;
    }
}
struct T { char p0[0x70]; s32 a[6]; s32 b[6]; s32 c[6]; };
extern "C" void BossDarkGaiaSecond_CStateAtk7_vfunc06_GAIA_2ND(T* t) {
    for (u32 i = 0; i < 6; i++) {
        StopH_0098F510(t->a[i]);
        StopH_0098F510(t->b[i]);
        StopH_0098F510(t->c[i]);
    }
}
