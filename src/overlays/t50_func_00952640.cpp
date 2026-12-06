#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
struct Self { u8 p0[0x64]; s32 i64; s32 i68; };
struct O { u8 p0[0xDA4]; s32 iDA4; u8 pDA8[0x10A8 - 0xDA8]; s32 i10A8; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_0087414C;
extern u8 D_009832E0[];
extern u8 D_009839B0[];
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839A0[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
s32 func_002AF860(void*, s32);
void func_002AFBD0(void*, s32);
O* func_00164070(Self*);
void func_00921CA0(O*, s32);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_0087414C) {
            func_002C2510(D_009832E0);
            func_00539F80(D_009832E0, (void*)func_002C2570, D_009839B0);
            D_0087414C = 1;
        }
        D_00873264 = (Mgr1*)D_009832E0;
    }
    return D_00873264;
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839A0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmFireMaster_CStateFireCharge_vfunc06_ENM_NIGH(Self* self) {
    O* o = func_00164070(self);
    s32 id = self->i68;
    if (id != -1) {
        Mgr1* m = GetMgr1();
        if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
        self->i68 = -1;
    }
    if (func_002AF860(GetMgr2(), o->i10A8)) func_002AFBD0(GetMgr2(), o->i10A8);
    if (func_002AF860(GetMgr2(), self->i64)) func_002AFBD0(GetMgr2(), self->i64);
    func_00921CA0(o, 1);
    o->iDA4 = 0;
}
