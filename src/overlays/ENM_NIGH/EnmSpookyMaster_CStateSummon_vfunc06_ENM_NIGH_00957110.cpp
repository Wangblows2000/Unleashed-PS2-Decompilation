/* w17: ENM_NIGH 0x00957110, 260 bytes. Query the lazily built cached manager with the id at +0x64; when it says so, release the id through the manager and reset it to -1; clear an owner word at +0xDA4; roles TENTATIVE. */
#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839C0[];
u8* func_00164070();
void func_002AF3C0(void* p);
s32 func_002AF860(void* p, s32 a);
void func_002AFBD0(void* p, s32 a);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF400(void* p, s32 f);
}
extern "C" void EnmSpookyMaster_CStateSummon_vfunc06_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839C0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    if (func_002AF860(D_00873234, *(s32*)(self + 0x64))) {
        if (!D_00873234) {
            if (!D_00874144) {
                func_002AF3C0(D_00983290);
                func_00539F80(D_00983290, (void*)func_002AF400, D_009839C0);
                D_00874144 = 1;
            }
            D_00873234 = D_00983290;
        }
        func_002AFBD0(D_00873234, *(s32*)(self + 0x64));
        *(s32*)(self + 0x64) = -1;
    }
    *(s32*)(o + 0xDA4) = 0;
}
