#include "common.h"
extern "C" u8 D_00983290[];
extern "C" u8 D_00983980[];
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" char* func_00164070();
extern "C" void func_002F72F0(void* p, s32 a, void* s);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" s32 func_002AF860(void* m, s32 id);
extern "C" void func_002AFCB0(void* m, s32 id, s32 a);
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
extern "C" void EnmCureMaster_CStateAvoid_vfunc06_ENM_NIGH() {
    char* s = func_00164070();
    *(s32*)(s + 0xD34) = 0;
    *(s32*)(s + 0xD98) = 1;
    *(s32*)(s + 0xD94) = 0;
    func_002F72F0(s + 0xB40, 0, s);
    *(s32*)(s + 0xD9C) = 1;
    *(s32*)(s + 0xDA0) = 1;
    if (func_002AF860(GetMgr(), *(s32*)(s + 0x1064)) != 0) {
        func_002AFCB0(GetMgr(), *(s32*)(s + 0x1064), 0);
    }
    func_00921BE0(s, 0);
}
