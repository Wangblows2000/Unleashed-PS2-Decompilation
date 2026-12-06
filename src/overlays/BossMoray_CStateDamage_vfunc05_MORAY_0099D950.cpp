#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874350;
extern u8 D_009A6450[];
extern u8 D_009A68D0[];
extern s32 D_009A37A8[];
extern s32 D_009A37C0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_002AFA30(void* m, s32 id, void* mat);
void func_002AFC50(void* m, s32 id);
void func_001F9EC0(void* m, s32 v);
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A68D0);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
struct M { u8 b[0x40]; };
class S {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
    u8 p20[0xA50 - 0x20]; s32 uA50; s32 uA54; u8 pA58[0xDC0 - 0xA58]; f32 uDC0;
    u8 pDC4[0x1074 - 0xDC4]; s32 u1074; u8 p1078[0x10C4 - 0x1078]; s32 u10C4;
};
extern "C" S* func_00164070();
extern "C" void func_00987980(S* s, s32 a, M* m);
extern "C" f32 func_0098D430(S* s);
extern "C" s32 func_0098D780(S* s, s32 a, s32 b, s32 c);
extern "C" void func_00987A10(S* s);
extern "C" void func_009862B0(S* s, s32 a);
extern "C" void BossMoray_CStateDamage_vfunc05_MORAY() {
    S* s = func_00164070();
    if (s->uA54 == 1) {
        M m;
        switch (s->uA50) {
        case 1:
            func_00987980(s, D_009A37A8[0], &m);
            func_001F9EC0(&m, 0x7FFF);
            break;
        case 2:
            func_00987980(s, D_009A37C0[0], &m);
            break;
        }
        func_002AFA30(Mgr2(), s->u1074, &m);
    }
    if (s->v28()) {
        s->uDC0 = func_0098D430(s);
        s->uA54 = 0;
        func_002AFC50(Mgr2(), s->u1074);
        func_0098D780(s, 0x251FAE, 1, s->u10C4);
        func_00987A10(s);
        func_009862B0(s, 0);
    }
}
