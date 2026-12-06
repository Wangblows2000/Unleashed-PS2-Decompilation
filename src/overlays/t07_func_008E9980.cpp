#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_00948690[];
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_009486A0[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
void func_002AFBD0(void* m, s32 id);
u8* func_00164070(void* s);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948690);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1*)D_009481A0;
    }
    return D_00873264;
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_009486A0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void EnmThunderBall_CStateAttack_vfunc06_ENM_DAY(void* self) {
    u8* o = func_00164070(self);
    *(s32*)(o + 0xA74) = 0;
    s32 id = *(s32*)(o + 0xA7C);
    if (id != -1) {
        Mgr1* m = GetMgr1();
        if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
        *(s32*)(o + 0xA7C) = -1;
    }
    if (*(s32*)(o + 0xA78) != -1) {
        func_002AFBD0(GetMgr2(), *(s32*)(o + 0xA78));
        *(s32*)(o + 0xA78) = -1;
    }
}
