#include "common.h"
extern "C" u8 D_00983290[];
extern "C" u8 D_00983980[];
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" char* func_00164070(void* a);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" s32 func_002AF860(void* m, s32 id);
extern "C" void func_002AFC50(void* m, s32 id);
extern "C" void func_0091D790(void* s, s32 a, s32 b, s32 c, s32 d, f32 e);
extern "C" void func_00921BE0(char* s, s32 a);
inline void* GetMgr() {
    if (D_00873234 == 0) {
        if (D_00874144 == 0) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983980);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmCureMaster_CStateDeath_vfunc04_ENM_NIGH(char* self) {
    char* s = func_00164070(self);
    *(s32*)(s + 0xDAC) = 0;
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    *(f32*)(self + 0x64) = 1.0f;
    if (*(s32*)(s + 0xD78) != 0) *(s32*)(s + 0xD8C) = 0;
    if (*(s32*)(s + 0xD8C) == 0) func_0091D790(s, 0x16, 0, 0, 0, 0.2f);
    func_00921BE0(s, 2);
    if (*(s32*)(s + 0xDA4) == 0) *(s32*)(s + 0xD74) = 1;
    *(s32*)(s + 0xD9C) = 0;
    if (func_002AF860(GetMgr(), *(s32*)(s + 0x1064)) != 0) {
        func_002AFC50(GetMgr(), *(s32*)(s + 0x1064));
    }
}
