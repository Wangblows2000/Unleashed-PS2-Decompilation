#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983720[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFBD0(void* m, s32 id);
u8* func_00164070(void* p);
s32 func_00680488();
void func_0023B0D0(void* p, s32 a);
void func_00914400(void* p, s32 a, s32 b);
f32 func_001F96E0(void* a, void* b);
void func_00913110(void* p, s32 a, s32 b, s32 c, f32 k);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983720);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmTitan_CStateDeath_vfunc04_ENM_NIGH(u8* self) {
    u32 i;
    u8* o = func_00164070(self);
    for (i = 0; i < 2; i++) {
        if (func_002AF860(GetMgr(), *(s32*)(o + (i << 2) + 0x1110))) {
            func_002AFBD0(GetMgr(), *(s32*)(o + (i << 2) + 0x1110));
        }
    }
    *(s32*)(self + 0x64) = 0;
    *(f32*)(self + 0x68) = 0.2f + 0.3f * (4.656613e-10f * (f32)func_00680488());
    *(s32*)(self + 0x60) = 0;
    func_0023B0D0(o, 0);
    *(s32*)(o + 0x117C) = 0;
    func_00914400(o, 0xB38AE, 0);
    if (*(s32*)(o + 0x1198) == 0) {
        if (func_001F96E0(o + 0x10E0, o + 0x1070) > 0.0f) {
            *(s32*)(self + 0x60) = 1;
            func_00913110(o, 6, 0, 0, 0.2f);
            *(s32*)(self + 0x5C) = 0;
        } else {
            *(s32*)(self + 0x60) = 0;
            func_00913110(o, 5, 0, 0, 0.2f);
            *(s32*)(self + 0x5C) = 1;
        }
    } else {
        *(s32*)(self + 0x68) = 0;
        *(s32*)(self + 0x5C) = 3;
    }
}
